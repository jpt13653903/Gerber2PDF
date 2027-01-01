/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "MainWindow.h"
//------------------------------------------------------------------------------

#include <QAction>
#include <QApplication>
#include <QCloseEvent>
#include <QDesktopServices>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QFontDatabase>
#include <QLabel>
#include <QMenuBar>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QRegularExpression>
#include <QScrollArea>
#include <QSettings>
#include <QSplitter>
#include <QStackedWidget>
#include <QStandardPaths>
#include <QStatusBar>
#include <QTabWidget>
#include <QTimer>
#include <QToolBar>
#include <QTreeWidget>
#include <QUrl>
#include <QVBoxLayout>

#ifdef HAVE_QTPDF
    #include <QBuffer>
    #include <QPdfDocument>
    #include <QPdfView>
#endif

#include "ColourEdit.h"
//------------------------------------------------------------------------------

namespace{
    const int RoleNode = Qt::UserRole;
    const int RoleA    = Qt::UserRole + 1;
    const int RoleB    = Qt::UserRole + 2;

    #ifdef Q_OS_WIN
        const char* cli_name = "gerber2pdf.exe";
    #else
        const char* cli_name = "gerber2pdf";
    #endif
}
//------------------------------------------------------------------------------
// Set-up
//------------------------------------------------------------------------------

MainWindow::MainWindow()
{
    create_widgets();
    create_actions();

    connect(&process, &QProcess::readyReadStandardOutput, this, &MainWindow::process_output);
    connect(&process, &QProcess::finished,                this, &MainWindow::process_finished);
    connect(&process, &QProcess::errorOccurred, this, [this](QProcess::ProcessError error){
        if(error != QProcess::FailedToStart) return;
        log->appendPlainText("Could not start " + process.program() + ": " + process.errorString());
        generate_action->setEnabled(true);
    });

    rebuild_tree();
    update_title();
    resize(1400, 850);

    statusBar()->showMessage("Add pages with Edit > Add pages from files, or open an existing job file.");
}
//------------------------------------------------------------------------------

void MainWindow::create_widgets()
{
    //--- Tree -----------------------------------------------------------------

    tree = new QTreeWidget;
    tree->setHeaderHidden(true);
    tree->setIconSize(QSize(32, 16));
    connect(tree, &QTreeWidget::itemSelectionChanged, this, &MainWindow::selection_changed);

    //--- Editors --------------------------------------------------------------

    empty_editor = new QWidget;
    {
        auto* label = new QLabel(
            "<p><b>Named layers</b> are built from several Gerber files, e.g. a filled "
            "board outline with the drill holes subtracted.  Pages use them by name.</p>"
            "<p><b>Pages</b> hold layers, drawn from the bottom up.  Each layer is a Gerber "
            "file or a named layer, with a colour, an optional texture and mirroring.</p>"
            "<p>Use the <i>Edit</i> menu, the toolbar or right-click to add items.</p>");
        label->setWordWrap(true);
        auto* layout = new QVBoxLayout(empty_editor);
        layout->addWidget(label);
        layout->addStretch();
    }

    document_editor   = new DocumentEditor  (&context);
    layer_editor      = new NamedLayerEditor(&context);
    page_editor       = new PageEditor      (&context);
    page_layer_editor = new PageLayerEditor (&context);

    editors = new QStackedWidget;
    editors->addWidget(empty_editor);
    editors->addWidget(document_editor);
    editors->addWidget(layer_editor);
    editors->addWidget(page_editor);
    editors->addWidget(page_layer_editor);

    connect(document_editor,   &DocumentEditor  ::changed, this, &MainWindow::job_changed);
    connect(layer_editor,      &NamedLayerEditor::changed, this, &MainWindow::job_changed);
    connect(page_editor,       &PageEditor      ::changed, this, &MainWindow::job_changed);
    connect(page_layer_editor, &PageLayerEditor ::changed, this, &MainWindow::job_changed);
    connect(layer_editor,      &NamedLayerEditor::renamed, this, &MainWindow::layer_renamed);

    auto* scroll = new QScrollArea;
    scroll->setWidget(editors);
    scroll->setWidgetResizable(true);

    //--- Output tabs ----------------------------------------------------------

    QFont fixed = QFontDatabase::systemFont(QFontDatabase::FixedFont);

    yaml_view = new QPlainTextEdit;
    yaml_view->setReadOnly(true);
    yaml_view->setFont(fixed);

    log = new QPlainTextEdit;
    log->setReadOnly(true);
    log->setFont(fixed);

    #ifdef HAVE_QTPDF
        pdf_buffer   = new QBuffer(this);
        pdf_document = new QPdfDocument(this);
        pdf_view     = new QPdfView;
        pdf_view->setDocument(pdf_document);
        pdf_view->setPageMode(QPdfView::PageMode::MultiPage);
        pdf_view->setZoomMode(QPdfView::ZoomMode::FitInView);
        preview = pdf_view;
    #else
        auto* label = new QLabel("This build has no built-in preview (Qt PDF was not found).\n"
                                 "Use Build > Open PDF in viewer instead.");
        label->setAlignment(Qt::AlignCenter);
        preview = label;
    #endif

    tabs = new QTabWidget;
    tabs->addTab(preview,   "Preview");
    tabs->addTab(yaml_view, "job.yaml");
    tabs->addTab(log,       "Log");

    yaml_timer = new QTimer(this);
    yaml_timer->setSingleShot(true);
    yaml_timer->setInterval(250);
    connect(yaml_timer, &QTimer::timeout, this, [this]{
        yaml_view->setPlainText(context.job.to_yaml());
    });

    //--- Layout ---------------------------------------------------------------

    auto* splitter = new QSplitter;
    splitter->addWidget(tree);
    splitter->addWidget(scroll);
    splitter->addWidget(tabs);
    splitter->setStretchFactor(0, 2);
    splitter->setStretchFactor(1, 3);
    splitter->setStretchFactor(2, 4);
    splitter->setSizes({280, 560, 560});

    setCentralWidget(splitter);
}
//------------------------------------------------------------------------------

void MainWindow::create_actions()
{
    //--- File -----------------------------------------------------------------

    QMenu* file_menu = menuBar()->addMenu("&File");
    file_menu->addAction("&New",        QKeySequence::New,    this, &MainWindow::file_new);
    file_menu->addAction("&Open...",    QKeySequence::Open,   this, &MainWindow::file_open);
    file_menu->addAction("&Save",       QKeySequence::Save,   this, &MainWindow::file_save);
    file_menu->addAction("Save &As...", QKeySequence::SaveAs, this, &MainWindow::file_save_as);
    file_menu->addSeparator();
    file_menu->addAction("&Quit",       QKeySequence::Quit,   this, &QWidget::close);

    //--- Edit -----------------------------------------------------------------

    QMenu* edit_menu = menuBar()->addMenu("&Edit");

    auto* add_pages_action = edit_menu->addAction("Add pages from &files...", this,
                                                  &MainWindow::add_pages_from_files);
    add_pages_action->setToolTip("Add one page per Gerber file");

    auto* add_page_action = edit_menu->addAction("Add &page", this, &MainWindow::add_page);

    add_layer_to_page_action = edit_menu->addAction("Add &layer to page", this,
                                                    &MainWindow::add_layer_to_page);

    auto* add_named_layer_action = edit_menu->addAction("Add &named layer", this,
                                                        &MainWindow::add_named_layer);
    edit_menu->addSeparator();

    remove_action    = edit_menu->addAction("&Remove",    this, &MainWindow::remove_selected);
    move_up_action   = edit_menu->addAction("Move &up",   this, [this]{ move_selected(-1); });
    move_down_action = edit_menu->addAction("Move &down", this, [this]{ move_selected(+1); });

    // Only while the tree has focus, so that Delete still works in text fields
    remove_action   ->setShortcut(QKeySequence::Delete);
    move_up_action  ->setShortcut(QKeySequence("Ctrl+Up"));
    move_down_action->setShortcut(QKeySequence("Ctrl+Down"));
    for(auto* action: {remove_action, move_up_action, move_down_action})
        action->setShortcutContext(Qt::WidgetWithChildrenShortcut);

    tree->addActions({add_pages_action, add_page_action, add_layer_to_page_action,
                      add_named_layer_action});
    auto* separator = new QAction(this);
    separator->setSeparator(true);
    tree->addAction(separator);
    tree->addActions({remove_action, move_up_action, move_down_action});
    tree->setContextMenuPolicy(Qt::ActionsContextMenu);

    //--- Build ----------------------------------------------------------------

    QMenu* build_menu = menuBar()->addMenu("&Build");
    generate_action = build_menu->addAction("&Generate PDF", this, &MainWindow::generate);
    generate_action->setShortcut(QKeySequence("F5"));
    auto* open_pdf_action = build_menu->addAction("&Open PDF in viewer", this,
                                                  &MainWindow::open_pdf_externally);
    build_menu->addSeparator();
    build_menu->addAction("&Locate gerber2pdf...", this, &MainWindow::locate_cli);

    //--- Help -----------------------------------------------------------------

    QMenu* help_menu = menuBar()->addMenu("&Help");
    help_menu->addAction("&About", this, [this]{
        QMessageBox::about(this, "About Gerber2PDF GUI",
            "<p><b>Gerber2PDF GUI</b> " GUI_VERSION "</p>"
            "<p>Builds a job file for Gerber2PDF, then runs the command-line tool "
            "to generate the PDF.</p>"
            "<p>The job file format is described in docs/user_guide in the "
            "Gerber2PDF repository.</p>"
            "<p>Licensed under the GNU GPL, version 3 or later.</p>");
    });

    //--- Toolbar --------------------------------------------------------------

    QToolBar* toolbar = addToolBar("Main");
    toolbar->setObjectName("main_toolbar");
    toolbar->setToolButtonStyle(Qt::ToolButtonTextOnly);
    toolbar->addAction(add_pages_action);
    toolbar->addAction(add_page_action);
    toolbar->addAction(add_layer_to_page_action);
    toolbar->addAction(add_named_layer_action);
    toolbar->addSeparator();
    toolbar->addAction(remove_action);
    toolbar->addAction(move_up_action);
    toolbar->addAction(move_down_action);
    toolbar->addSeparator();
    toolbar->addAction(generate_action);
    toolbar->addAction(open_pdf_action);
}
//------------------------------------------------------------------------------
// Tree
//------------------------------------------------------------------------------

MainWindow::Node MainWindow::node_type(const QTreeWidgetItem* item)
{
    if(!item) return Node::Document;
    return Node(item->data(0, RoleNode).toInt());
}
//------------------------------------------------------------------------------

int MainWindow::node_index(const QTreeWidgetItem* item, int which)
{
    if(!item) return -1;
    return item->data(0, which == 0 ? RoleA : RoleB).toInt();
}
//------------------------------------------------------------------------------

void MainWindow::rebuild_tree(Node select, int a, int b)
{
    const Job& job = context.job;

    QSignalBlocker blocker(tree);
    tree->clear();

    auto make_item = [](QTreeWidgetItem* parent, Node node, int a = -1, int b = -1){
        auto* item = new QTreeWidgetItem(parent);
        item->setData(0, RoleNode, int(node));
        item->setData(0, RoleA,    a);
        item->setData(0, RoleB,    b);
        return item;
    };

    auto* root = tree->invisibleRootItem();
    QTreeWidgetItem* selected = nullptr;

    auto* document = make_item(root, Node::Document);
    if(select == Node::Document) selected = document;

    auto* layers = make_item(root, Node::LayersGroup);
    if(select == Node::LayersGroup) selected = layers;
    for(int n = 0; n < job.layers.size(); n++){
        auto* item = make_item(layers, Node::Layer, n);
        if(select == Node::Layer && a == n) selected = item;
    }

    auto* pages = make_item(root, Node::PagesGroup);
    if(select == Node::PagesGroup) selected = pages;
    for(int n = 0; n < job.pages.size(); n++){
        auto* page = make_item(pages, Node::Page, n);
        if(select == Node::Page && a == n) selected = page;

        for(int m = 0; m < job.pages[n].layers.size(); m++){
            auto* item = make_item(page, Node::PageLayer, n, m);
            if(select == Node::PageLayer && a == n && b == m) selected = item;
        }
    }

    for(QTreeWidgetItemIterator it(tree); *it; ++it) update_item_text(*it);
    tree->expandAll();

    blocker.unblock();
    tree->setCurrentItem(selected ? selected : document);
    selection_changed();

    yaml_timer->start();
}
//------------------------------------------------------------------------------

void MainWindow::update_item_text(QTreeWidgetItem* item)
{
    const Job& job = context.job;
    int a = node_index(item, 0);
    int b = node_index(item, 1);

    switch(node_type(item)){
        case Node::Document:
            item->setText(0, "Document");
            break;

        case Node::LayersGroup:
            item->setText(0, QString("Named layers (%1)").arg(job.layers.size()));
            break;

        case Node::Layer:
            item->setText(0, job.layers[a].name.isEmpty() ? "(unnamed layer)"
                                                          : job.layers[a].name);
            break;

        case Node::PagesGroup:
            item->setText(0, QString("Pages (%1)").arg(job.pages.size()));
            break;

        case Node::Page:
            item->setText(0, job.pages[a].display_name());
            break;

        case Node::PageLayer:{
            const PageLayer& layer = job.pages[a].layers[b];
            QString text = layer.source.isEmpty() ? "(no source)" : layer.source;
            if(layer.named) text = "[" + text + "]";
            item->setText(0, text);
            item->setIcon(0, ColourEdit::swatch(ColourEdit::to_qcolor(layer.colour)));
            item->setToolTip(0, layer.named ? "Named layer" : "Gerber file");
            break;
        }
    }
}
//------------------------------------------------------------------------------

void MainWindow::selection_changed()
{
    QTreeWidgetItem* item = tree->currentItem();
    int a = node_index(item, 0);
    int b = node_index(item, 1);

    switch(node_type(item)){
        case Node::Document:
            document_editor->load();
            editors->setCurrentWidget(document_editor);
            break;

        case Node::Layer:
            layer_editor->load(a);
            editors->setCurrentWidget(layer_editor);
            break;

        case Node::Page:
            page_editor->load(a);
            editors->setCurrentWidget(page_editor);
            break;

        case Node::PageLayer:
            page_layer_editor->load(a, b);
            editors->setCurrentWidget(page_layer_editor);
            break;

        default:
            editors->setCurrentWidget(empty_editor);
            break;
    }
    update_actions();
}
//------------------------------------------------------------------------------

void MainWindow::update_actions()
{
    Node node = node_type(tree->currentItem());

    bool removable = node == Node::Layer || node == Node::Page || node == Node::PageLayer;
    remove_action   ->setEnabled(removable);
    move_up_action  ->setEnabled(removable);
    move_down_action->setEnabled(removable);

    add_layer_to_page_action->setEnabled(node == Node::Page || node == Node::PageLayer);
}
//------------------------------------------------------------------------------
// Editing
//------------------------------------------------------------------------------

void MainWindow::job_changed()
{
    modified = true;
    update_title();

    // Labels depend on each other (e.g. a page is named after its first layer)
    for(QTreeWidgetItemIterator it(tree); *it; ++it) update_item_text(*it);

    yaml_timer->start();
}
//------------------------------------------------------------------------------

void MainWindow::layer_renamed(const QString& old_name, const QString& new_name)
{
    for(auto& page: context.job.pages){
        for(auto& layer: page.layers){
            if(layer.named && layer.source == old_name) layer.source = new_name;
        }
    }
}
//------------------------------------------------------------------------------

void MainWindow::add_page()
{
    QTreeWidgetItem* item = tree->currentItem();
    Node node = node_type(item);

    int index = context.job.pages.size();
    if(node == Node::Page || node == Node::PageLayer) index = node_index(item) + 1;

    Page page;
    page.layers << PageLayer();
    context.job.pages.insert(index, page);

    job_changed();
    rebuild_tree(Node::PageLayer, index, 0);
}
//------------------------------------------------------------------------------

void MainWindow::add_pages_from_files()
{
    QStringList files = QFileDialog::getOpenFileNames(this, "Add one page per file",
        context.base_dir(),
        "Gerber and drill files (*.gbr *.grb *.ger *.gtl *.gbl *.gts *.gbs *.gto "
        "*.gbo *.gko *.gm1 *.drl *.xln *.exc *.txt);;All files (*)");
    if(files.isEmpty()) return;

    for(const auto& file: files){
        Page page;
        PageLayer layer;
        layer.source = context.to_job_path(file);
        page.layers << layer;
        context.job.pages << page;
    }

    job_changed();
    rebuild_tree(Node::Page, context.job.pages.size() - 1);
}
//------------------------------------------------------------------------------

void MainWindow::add_layer_to_page()
{
    QTreeWidgetItem* item = tree->currentItem();
    Node node = node_type(item);
    if(node != Node::Page && node != Node::PageLayer) return;

    int page  = node_index(item, 0);
    auto& layers = context.job.pages[page].layers;
    int index = node == Node::PageLayer ? node_index(item, 1) + 1 : layers.size();

    layers.insert(index, PageLayer());

    job_changed();
    rebuild_tree(Node::PageLayer, page, index);
}
//------------------------------------------------------------------------------

void MainWindow::add_named_layer()
{
    NamedLayer layer;
    layer.name = QString("Layer %1").arg(context.job.layers.size() + 1);
    layer.steps << MakeStep();
    context.job.layers << layer;

    job_changed();
    rebuild_tree(Node::Layer, context.job.layers.size() - 1);
}
//------------------------------------------------------------------------------

void MainWindow::remove_selected()
{
    QTreeWidgetItem* item = tree->currentItem();
    int a = node_index(item, 0);
    int b = node_index(item, 1);
    Job& job = context.job;

    switch(node_type(item)){
        case Node::Layer:{
            int uses = 0;
            for(const auto& page: job.pages)
                for(const auto& layer: page.layers)
                    if(layer.named && layer.source == job.layers[a].name) uses++;

            if(uses && QMessageBox::question(this, "Remove named layer",
                   QString("\"%1\" is used by %2 page layer(s).  Remove it anyway?")
                       .arg(job.layers[a].name).arg(uses)) != QMessageBox::Yes)
                return;

            job.layers.removeAt(a);
            job_changed();
            rebuild_tree(job.layers.isEmpty() ? Node::LayersGroup : Node::Layer,
                         qMin(a, int(job.layers.size()) - 1));
            break;
        }

        case Node::Page:
            job.pages.removeAt(a);
            job_changed();
            rebuild_tree(job.pages.isEmpty() ? Node::PagesGroup : Node::Page,
                         qMin(a, int(job.pages.size()) - 1));
            break;

        case Node::PageLayer:{
            auto& layers = job.pages[a].layers;
            layers.removeAt(b);
            job_changed();
            if(layers.isEmpty()) rebuild_tree(Node::Page, a);
            else                 rebuild_tree(Node::PageLayer, a, qMin(b, int(layers.size()) - 1));
            break;
        }

        default:
            break;
    }
}
//------------------------------------------------------------------------------

void MainWindow::move_selected(int offset)
{
    QTreeWidgetItem* item = tree->currentItem();
    int a = node_index(item, 0);
    int b = node_index(item, 1);
    Job& job = context.job;

    switch(node_type(item)){
        case Node::Layer:
            if(a + offset < 0 || a + offset >= job.layers.size()) return;
            job.layers.swapItemsAt(a, a + offset);
            job_changed();
            rebuild_tree(Node::Layer, a + offset);
            break;

        case Node::Page:
            if(a + offset < 0 || a + offset >= job.pages.size()) return;
            job.pages.swapItemsAt(a, a + offset);
            job_changed();
            rebuild_tree(Node::Page, a + offset);
            break;

        case Node::PageLayer:{
            auto& layers = job.pages[a].layers;
            if(b + offset < 0 || b + offset >= layers.size()) return;
            layers.swapItemsAt(b, b + offset);
            job_changed();
            rebuild_tree(Node::PageLayer, a, b + offset);
            break;
        }

        default:
            break;
    }
}
//------------------------------------------------------------------------------
// Files
//------------------------------------------------------------------------------

void MainWindow::update_title()
{
    QString name = context.job_path.isEmpty() ? "Untitled"
                                              : QFileInfo(context.job_path).fileName();
    setWindowTitle(name + "[*] - Gerber2PDF");
    setWindowModified(modified);
}
//------------------------------------------------------------------------------

bool MainWindow::maybe_save()
{
    if(!modified) return true;

    auto answer = QMessageBox::warning(this, "Unsaved changes",
        "The job has unsaved changes.  Save them first?",
        QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel);

    if(answer == QMessageBox::Save)    return file_save();
    if(answer == QMessageBox::Discard) return true;
    return false;
}
//------------------------------------------------------------------------------

bool MainWindow::save_to(const QString& path)
{
    QString absolute = QFileInfo(path).absoluteFilePath();

    if(warn_on_save && absolute == context.job_path){
        auto answer = QMessageBox::question(this, "Overwrite job file",
            "This job file contains comments or YAML anchors, which the GUI does "
            "not keep.  Overwrite it anyway?\n\n"
            "Choose No to save under a different name instead.");
        if(answer != QMessageBox::Yes) return file_save_as();
    }

    // Keep relative paths pointing at the same files
    QDir new_dir = QFileInfo(absolute).absoluteDir();
    context.job.rebase_paths(QDir(context.base_dir()), new_dir);

    QFile file(absolute);
    if(!file.open(QIODevice::WriteOnly | QIODevice::Truncate)){
        QMessageBox::critical(this, "Save failed",
            QString("Cannot write \"%1\":\n%2").arg(absolute, file.errorString()));
        return false;
    }
    file.write(context.job.to_yaml().toUtf8());
    file.close();

    context.job_path = absolute;
    modified         = false;
    warn_on_save     = false;

    update_title();
    selection_changed(); // paths may have changed
    yaml_timer->start();
    statusBar()->showMessage("Saved " + absolute, 5000);
    return true;
}
//------------------------------------------------------------------------------

void MainWindow::load_job(const QString& path)
{
    QFile file(path);
    if(!file.open(QIODevice::ReadOnly)){
        QMessageBox::critical(this, "Open failed",
            QString("Cannot read \"%1\":\n%2").arg(path, file.errorString()));
        return;
    }
    QByteArray source = file.readAll();

    Job         job;
    QString     error;
    QStringList ignored;
    if(!job.from_yaml(source, error, ignored)){
        QMessageBox::critical(this, "Open failed", path + "\n\n" + error);
        return;
    }

    context.job      = job;
    context.job_path = QFileInfo(path).absoluteFilePath();
    modified         = false;
    warn_on_save     = source.contains('#') || source.contains('&');

    log->clear();
    if(!ignored.isEmpty()){
        log->appendPlainText("These keys are not known to the GUI and will not be saved:");
        for(const auto& key: ignored) log->appendPlainText("  " + key);
        tabs->setCurrentWidget(log);
    }

    #ifdef HAVE_QTPDF
        pdf_document->close();
    #endif
    QString pdf = output_pdf();
    if(QFileInfo::exists(pdf)) show_pdf(pdf);

    update_title();
    rebuild_tree();
    statusBar()->showMessage("Opened " + context.job_path, 5000);
}
//------------------------------------------------------------------------------

void MainWindow::open(const QString& path)
{
    load_job(path);
}
//------------------------------------------------------------------------------

void MainWindow::file_new()
{
    if(!maybe_save()) return;

    context      = Context();
    modified     = false;
    warn_on_save = false;

    #ifdef HAVE_QTPDF
        pdf_document->close();
    #endif
    log->clear();

    update_title();
    rebuild_tree();
}
//------------------------------------------------------------------------------

void MainWindow::file_open()
{
    if(!maybe_save()) return;

    QString path = QFileDialog::getOpenFileName(this, "Open job file", context.base_dir(),
                                                "Job files (*.yaml *.yml);;All files (*)");
    if(!path.isEmpty()) load_job(path);
}
//------------------------------------------------------------------------------

bool MainWindow::file_save()
{
    if(context.job_path.isEmpty()) return file_save_as();
    return save_to(context.job_path);
}
//------------------------------------------------------------------------------

bool MainWindow::file_save_as()
{
    QString start = context.job_path.isEmpty() ? context.base_dir() + "/job.yaml"
                                               : context.job_path;
    QString path = QFileDialog::getSaveFileName(this, "Save job file", start,
                                                "Job files (*.yaml)");
    if(path.isEmpty()) return false;
    if(!path.endsWith(".yaml", Qt::CaseInsensitive) &&
       !path.endsWith(".yml",  Qt::CaseInsensitive)) path += ".yaml";

    warn_on_save = false; // a new file: nothing to lose
    return save_to(path);
}
//------------------------------------------------------------------------------

void MainWindow::closeEvent(QCloseEvent* event)
{
    if(!maybe_save()){
        event->ignore();
        return;
    }
    if(process.state() != QProcess::NotRunning){
        process.kill();
        process.waitForFinished(2000);
    }
    event->accept();
}
//------------------------------------------------------------------------------
// Running the CLI
//------------------------------------------------------------------------------

QString MainWindow::find_cli() const
{
    QSettings settings;
    QString configured = settings.value("cli_path").toString();
    if(!configured.isEmpty() && QFileInfo(configured).isExecutable()) return configured;

    // Next to the GUI, or in the repository's bin folder when run from a build
    QDir app_dir(QCoreApplication::applicationDirPath());
    for(const char* relative: {".", "../bin", "../../bin", "../../../bin"}){
        QString candidate = app_dir.absoluteFilePath(QString(relative) + "/" + cli_name);
        if(QFileInfo(candidate).isExecutable()) return QDir::cleanPath(candidate);
    }

    return QStandardPaths::findExecutable("gerber2pdf");
}
//------------------------------------------------------------------------------

void MainWindow::locate_cli()
{
    #ifdef Q_OS_WIN
        const char* filter = "gerber2pdf (gerber2pdf.exe);;Programs (*.exe)";
    #else
        const char* filter = "gerber2pdf (gerber2pdf);;All files (*)";
    #endif

    QString path = QFileDialog::getOpenFileName(this, "Locate the gerber2pdf program",
                                                find_cli(), filter);
    if(path.isEmpty()) return;

    QSettings().setValue("cli_path", path);
    statusBar()->showMessage("Using " + path, 5000);
}
//------------------------------------------------------------------------------

QString MainWindow::output_pdf() const
{
    return context.to_absolute(context.job.output_pdf());
}
//------------------------------------------------------------------------------

void MainWindow::generate()
{
    if(process.state() != QProcess::NotRunning) return;

    QStringList problems = context.job.check();
    if(!problems.isEmpty()){
        auto answer = QMessageBox::warning(this, "Problems in the job",
            problems.join("\n") + "\n\nGenerate anyway?",
            QMessageBox::Yes | QMessageBox::No);
        if(answer != QMessageBox::Yes) return;
    }

    // The CLI reads the job from disk
    if(context.job_path.isEmpty() || modified){
        if(!file_save()) return;
    }

    QString cli = find_cli();
    if(cli.isEmpty()){
        QMessageBox::information(this, "gerber2pdf not found",
            "The gerber2pdf command-line program was not found next to the GUI, "
            "in the repository's bin folder or on the PATH.  Please locate it.");
        locate_cli();
        cli = find_cli();
        if(cli.isEmpty()) return;
    }

    QStringList arguments = {QFileInfo(context.job_path).fileName(), "-silentexit"};

    log->clear();
    log->appendPlainText("> " + cli + " " + arguments.join(' ') + "\n");
    tabs->setCurrentWidget(log);

    process.setProgram(cli);
    process.setArguments(arguments);
    process.setWorkingDirectory(context.base_dir());
    process.setProcessChannelMode(QProcess::MergedChannels);

    process_start = QDateTime::currentDateTime();
    generate_action->setEnabled(false);
    process.start();
    process.closeWriteChannel(); // in case it waits for Enter anyway
}
//------------------------------------------------------------------------------

void MainWindow::process_output()
{
    static const QRegularExpression ansi("\x1B\\[[0-9;]*[A-Za-z]");

    QString text = QString::fromLocal8Bit(process.readAllStandardOutput());
    text.remove(ansi);
    text.remove('\r');

    log->moveCursor(QTextCursor::End);
    log->insertPlainText(text);
    log->moveCursor(QTextCursor::End);
}
//------------------------------------------------------------------------------

void MainWindow::process_finished(int exit_code, QProcess::ExitStatus status)
{
    generate_action->setEnabled(true);

    QString   pdf  = output_pdf();
    QFileInfo info(pdf);
    bool fresh = info.exists() && info.lastModified() >= process_start.addSecs(-2);

    log->appendPlainText("");
    if(status != QProcess::NormalExit)
        log->appendPlainText("gerber2pdf crashed.");
    else if(exit_code != 0)
        log->appendPlainText(QString("gerber2pdf exited with code %1.").arg(exit_code));

    if(fresh){
        log->appendPlainText("Wrote " + pdf);
        statusBar()->showMessage("Wrote " + pdf, 5000);
        show_pdf(pdf);
    }
    else{
        log->appendPlainText("The PDF was not written: " + pdf);
        statusBar()->showMessage("Generating the PDF failed; see the log.", 5000);
    }
}
//------------------------------------------------------------------------------

void MainWindow::show_pdf(const QString& path)
{
    #ifdef HAVE_QTPDF
        // Load from memory: QPdfDocument::load(path) keeps the file open, and
        // Windows would then stop the CLI from overwriting it
        QFile file(path);
        if(!file.open(QIODevice::ReadOnly)){
            log->appendPlainText("The preview could not read " + path);
            return;
        }
        pdf_document->close();
        pdf_buffer  ->close();
        pdf_buffer  ->setData(file.readAll());
        pdf_buffer  ->open(QIODevice::ReadOnly);
        pdf_document->load(pdf_buffer);
        tabs->setCurrentWidget(preview);
    #else
        Q_UNUSED(path);
    #endif
}
//------------------------------------------------------------------------------

void MainWindow::open_pdf_externally()
{
    QString pdf = output_pdf();
    if(!QFileInfo::exists(pdf)){
        QMessageBox::information(this, "No PDF yet",
            "The PDF does not exist yet.  Generate it first (F5).\n\n" + pdf);
        return;
    }
    QDesktopServices::openUrl(QUrl::fromLocalFile(pdf));
}
//------------------------------------------------------------------------------
