/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "Editors.h"
//------------------------------------------------------------------------------

#include <QCheckBox>
#include <QComboBox>
#include <QFileDialog>
#include <QFileInfo>
#include <QFormLayout>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QTableWidget>
#include <QToolButton>
#include <QVBoxLayout>

#include "ColourEdit.h"
//------------------------------------------------------------------------------

namespace{
    const char* gerber_filter =
        "Gerber and drill files (*.gbr *.grb *.ger *.gtl *.gbl *.gts *.gbs *.gto "
        "*.gbo *.gko *.gm1 *.drl *.xln *.exc *.txt);;All files (*)";

    QLabel* heading(const QString& text)
    {
        auto* label = new QLabel("<b>" + text + "</b>");
        label->setContentsMargins(0, 0, 0, 6);
        return label;
    }

    QLabel* note(const QString& text)
    {
        auto* label = new QLabel(text);
        label->setWordWrap(true);
        label->setStyleSheet("color: palette(placeholder-text);");
        return label;
    }
}
//------------------------------------------------------------------------------
// Context
//------------------------------------------------------------------------------

QString Context::base_dir() const
{
    if(job_path.isEmpty()) return QDir::currentPath();
    return QFileInfo(job_path).absolutePath();
}
//------------------------------------------------------------------------------

QString Context::to_job_path(const QString& absolute) const
{
    if(job_path.isEmpty()) return QDir::cleanPath(absolute);
    return QDir(base_dir()).relativeFilePath(absolute);
}
//------------------------------------------------------------------------------

QString Context::to_absolute(const QString& path) const
{
    if(path.isEmpty() || QFileInfo(path).isAbsolute()) return path;
    return QDir::cleanPath(QDir(base_dir()).absoluteFilePath(path));
}
//------------------------------------------------------------------------------
// FileEdit
//------------------------------------------------------------------------------

FileEdit::FileEdit(Context* context, Kind kind, QWidget* parent):
    QWidget(parent),
    context(context),
    kind   (kind)
{
    edit = new QLineEdit;
    auto* button = new QToolButton;
    button->setText("...");
    button->setToolTip("Browse");

    auto* layout = new QHBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(edit, 1);
    layout->addWidget(button);

    connect(edit,   &QLineEdit::textEdited, this, &FileEdit::changed);
    connect(button, &QToolButton::clicked,  this, &FileEdit::browse);
}
//------------------------------------------------------------------------------

QString FileEdit::text() const
{
    return edit->text();
}
//------------------------------------------------------------------------------

void FileEdit::set_text(const QString& text)
{
    edit->setText(text);
}
//------------------------------------------------------------------------------

void FileEdit::browse()
{
    QString start = context->to_absolute(edit->text());
    if(start.isEmpty()) start = context->base_dir();

    QString path;
    switch(kind){
        case Kind::Gerber:
            path = QFileDialog::getOpenFileName(this, "Choose a Gerber or drill file",
                                                start, gerber_filter);
            break;

        case Kind::Png:
            path = QFileDialog::getOpenFileName(this, "Choose a 512 x 512 PNG texture",
                                                start, "PNG images (*.png)");
            break;

        case Kind::OutputPdf:
            if(!start.isEmpty() && !start.endsWith(".pdf")) start += ".pdf";
            path = QFileDialog::getSaveFileName(this, "Output PDF", start,
                                                "PDF files (*.pdf)");
            if(path.endsWith(".pdf", Qt::CaseInsensitive)) path.chop(4);
            break;
    }
    if(path.isEmpty()) return;

    edit->setText(context->to_job_path(path));
    emit changed(edit->text());
}
//------------------------------------------------------------------------------
// DocumentEditor
//------------------------------------------------------------------------------

DocumentEditor::DocumentEditor(Context* context, QWidget* parent):
    QWidget(parent),
    context(context)
{
    output           = new FileEdit(context, FileEdit::Kind::OutputPdf);
    title            = new QLineEdit;
    author           = new QLineEdit;
    subject          = new QLineEdit;
    keywords         = new QLineEdit;
    warnings         = new QCheckBox("Warn about deprecated Gerber features");
    cmyk             = new QCheckBox("Write the PDF in the CMYK colour space");
    name_is_filename = new QCheckBox("Use file names for layer bookmarks");
    page_size        = new QComboBox;
    orientation      = new QComboBox;
    scale_to_fit     = new QCheckBox("Scale the image to fit the paper");
    background       = new ColourEdit("Transparent", false);

    page_size  ->addItems(names::page_sizes);
    orientation->addItems(names::orientations);

    output  ->setToolTip("Without the .pdf extension.  Leave empty to name it after the last file.");
    title   ->setPlaceholderText("Defaults to the output file name");
    keywords->setPlaceholderText("e.g. PCB, fabrication, USB");

    auto* output_group  = new QGroupBox("Output");
    auto* output_layout = new QFormLayout(output_group);
    output_layout->addRow("Output file:", output);
    output_layout->addRow("",             cmyk);
    output_layout->addRow("",             warnings);

    auto* properties_group  = new QGroupBox("Document properties");
    auto* properties_layout = new QFormLayout(properties_group);
    properties_layout->addRow("Title:",    title);
    properties_layout->addRow("Author:",   author);
    properties_layout->addRow("Subject:",  subject);
    properties_layout->addRow("Keywords:", keywords);
    properties_layout->addRow("",          name_is_filename);

    auto* defaults_group  = new QGroupBox("Page defaults");
    auto* defaults_layout = new QFormLayout(defaults_group);
    defaults_layout->addRow("Page size:",   page_size);
    defaults_layout->addRow("Orientation:", orientation);
    defaults_layout->addRow("",             scale_to_fit);
    defaults_layout->addRow("Background:",  background);
    defaults_layout->addRow(note("Orientation and scaling only apply to A3, A4 and letter.  "
                                 "Each page can override these."));

    auto* layout = new QVBoxLayout(this);
    layout->addWidget(heading("Document"));
    layout->addWidget(output_group);
    layout->addWidget(properties_group);
    layout->addWidget(defaults_group);
    layout->addStretch();

    for(auto* edit: {title, author, subject, keywords})
        connect(edit, &QLineEdit::textEdited, this, &DocumentEditor::store);
    for(auto* check: {warnings, cmyk, name_is_filename, scale_to_fit})
        connect(check, &QCheckBox::toggled, this, &DocumentEditor::store);
    for(auto* combo: {page_size, orientation})
        connect(combo, &QComboBox::currentIndexChanged, this, &DocumentEditor::store);
    connect(output,     &FileEdit::changed,   this, &DocumentEditor::store);
    connect(background, &ColourEdit::changed, this, &DocumentEditor::store);
}
//------------------------------------------------------------------------------

void DocumentEditor::load()
{
    const Job& job = context->job;
    updating = true;

    output          ->set_text  (job.output);
    title           ->setText   (job.title);
    author          ->setText   (job.author);
    subject         ->setText   (job.subject);
    keywords        ->setText   (job.keywords);
    warnings        ->setChecked(job.warnings);
    cmyk            ->setChecked(job.cmyk);
    name_is_filename->setChecked(job.name_is_filename);
    page_size       ->setCurrentText(job.page_size);
    orientation     ->setCurrentText(job.orientation);
    scale_to_fit    ->setChecked(job.scale_to_fit);
    background      ->set_colour(job.background);

    updating = false;
}
//------------------------------------------------------------------------------

void DocumentEditor::store()
{
    if(updating) return;

    Job& job = context->job;
    job.output           = output->text();
    job.title            = title->text();
    job.author           = author->text();
    job.subject          = subject->text();
    job.keywords         = keywords->text();
    job.warnings         = warnings->isChecked();
    job.cmyk             = cmyk->isChecked();
    job.name_is_filename = name_is_filename->isChecked();
    job.page_size        = page_size->currentText();
    job.orientation      = orientation->currentText();
    job.scale_to_fit     = scale_to_fit->isChecked();
    job.background       = background->colour();

    emit changed();
}
//------------------------------------------------------------------------------
// NamedLayerEditor
//------------------------------------------------------------------------------

enum StepColumn{ ColumnOperation, ColumnFile, ColumnFill, ColumnNegative };
//------------------------------------------------------------------------------

NamedLayerEditor::NamedLayerEditor(Context* context, QWidget* parent):
    QWidget(parent),
    context(context)
{
    name  = new QLineEdit;
    steps = new QTableWidget(0, 4);
    steps->setHorizontalHeaderLabels({"Operation", "File", "Fill", "Negative"});
    steps->setSelectionBehavior(QAbstractItemView::SelectRows);
    steps->setSelectionMode    (QAbstractItemView::SingleSelection);
    steps->horizontalHeader()->setSectionResizeMode(ColumnFile, QHeaderView::Stretch);
    steps->horizontalHeader()->setSectionResizeMode(ColumnOperation, QHeaderView::ResizeToContents);
    steps->horizontalHeader()->setSectionResizeMode(ColumnFill,      QHeaderView::ResizeToContents);
    steps->horizontalHeader()->setSectionResizeMode(ColumnNegative,  QHeaderView::ResizeToContents);

    auto* add    = new QPushButton("Add step");
    auto* remove = new QPushButton("Remove");
    auto* up     = new QPushButton("Move up");
    auto* down   = new QPushButton("Move down");

    auto* buttons = new QHBoxLayout;
    buttons->addWidget(add);
    buttons->addWidget(remove);
    buttons->addWidget(up);
    buttons->addWidget(down);
    buttons->addStretch();

    auto* form = new QFormLayout;
    form->addRow("Name:", name);

    auto* layout = new QVBoxLayout(this);
    layout->addWidget(heading("Named layer"));
    layout->addLayout(form);
    layout->addWidget(new QLabel("Steps, applied in order:"));
    layout->addWidget(steps, 1);
    layout->addLayout(buttons);
    layout->addWidget(note(
        "The first step starts the layer from a file.  Each following step "
        "combines another file into the result: union adds it, intersect keeps "
        "only what it covers, subtract removes what it covers.  Fill turns closed "
        "outlines into areas (e.g. a board outline); negative inverts the file "
        "first.  Select a step by clicking its number."));

    connect(name, &QLineEdit::textEdited, this, [this](const QString& text){
        if(updating || index < 0) return;
        QString old_name = layer().name;
        layer().name = text;
        emit renamed(old_name, text);
        emit changed();
    });
    connect(add,    &QPushButton::clicked, this, &NamedLayerEditor::add_step);
    connect(remove, &QPushButton::clicked, this, &NamedLayerEditor::remove_step);
    connect(up,     &QPushButton::clicked, this, [this]{ move_step(-1); });
    connect(down,   &QPushButton::clicked, this, [this]{ move_step(+1); });
}
//------------------------------------------------------------------------------

NamedLayer& NamedLayerEditor::layer()
{
    return context->job.layers[index];
}
//------------------------------------------------------------------------------

void NamedLayerEditor::load(int index)
{
    this->index = index;

    updating = true;
    name->setText(layer().name);
    updating = false;

    fill_table();
}
//------------------------------------------------------------------------------

void NamedLayerEditor::fill_table()
{
    updating = true;

    auto& list = layer().steps;

    // The first step is always "from", the others never are
    for(int row = 0; row < list.size(); row++){
        MakeStep& step = list[row];
        if(row == 0) step.operation = MakeStep::Operation::From;
        else if(step.operation == MakeStep::Operation::From)
            step.operation = MakeStep::Operation::Union;
    }

    steps->setRowCount(list.size());
    for(int row = 0; row < list.size(); row++){
        const MakeStep& step = list[row];

        auto* operation = new QComboBox;
        if(row == 0){
            operation->addItem("from");
            operation->setEnabled(false);
        }
        else{
            operation->addItems({"union", "intersect", "subtract"});
            operation->setCurrentIndex(int(step.operation) - 1);
        }

        auto* file = new FileEdit(context, FileEdit::Kind::Gerber);
        file->set_text(step.file);

        auto* fill     = new QCheckBox;
        auto* negative = new QCheckBox;
        fill    ->setChecked(step.fill);
        negative->setChecked(step.negative);
        fill    ->setToolTip("Fill closed outlines");
        negative->setToolTip("Invert this file before combining it");

        steps->setCellWidget(row, ColumnOperation, operation);
        steps->setCellWidget(row, ColumnFile,      file);
        steps->setCellWidget(row, ColumnFill,      fill);
        steps->setCellWidget(row, ColumnNegative,  negative);

        connect(operation, &QComboBox::currentIndexChanged, this, [this, row](int value){
            if(updating || row == 0) return;
            layer().steps[row].operation = MakeStep::Operation(value + 1);
            steps->selectRow(row);
            emit changed();
        });
        connect(file, &FileEdit::changed, this, [this, row](const QString& text){
            if(updating) return;
            layer().steps[row].file = text;
            steps->selectRow(row);
            emit changed();
        });
        connect(fill, &QCheckBox::toggled, this, [this, row](bool checked){
            if(updating) return;
            layer().steps[row].fill = checked;
            steps->selectRow(row);
            emit changed();
        });
        connect(negative, &QCheckBox::toggled, this, [this, row](bool checked){
            if(updating) return;
            layer().steps[row].negative = checked;
            steps->selectRow(row);
            emit changed();
        });
    }
    updating = false;
}
//------------------------------------------------------------------------------

void NamedLayerEditor::add_step()
{
    if(index < 0) return;

    MakeStep step;
    step.operation = layer().steps.isEmpty() ? MakeStep::Operation::From
                                             : MakeStep::Operation::Subtract;
    layer().steps << step;

    fill_table();
    steps->selectRow(layer().steps.size() - 1);
    emit changed();
}
//------------------------------------------------------------------------------

void NamedLayerEditor::remove_step()
{
    int row = steps->currentRow();
    if(index < 0 || row < 0 || row >= layer().steps.size()) return;

    layer().steps.removeAt(row);

    fill_table();
    steps->selectRow(qMin(row, int(layer().steps.size()) - 1));
    emit changed();
}
//------------------------------------------------------------------------------

void NamedLayerEditor::move_step(int offset)
{
    int row    = steps->currentRow();
    int target = row + offset;
    if(index < 0 || row < 0 || target < 0 || target >= layer().steps.size()) return;

    // Keep the operations in place, so that moving a step to the top does not
    // silently turn "subtract" into "from" and the old first step into "union"
    auto& list = layer().steps;
    if(row == 0 || target == 0) std::swap(list[row].operation, list[target].operation);
    list.swapItemsAt(row, target);

    fill_table();
    steps->selectRow(target);
    emit changed();
}
//------------------------------------------------------------------------------
// PageEditor
//------------------------------------------------------------------------------

PageEditor::PageEditor(Context* context, QWidget* parent):
    QWidget(parent),
    context(context)
{
    name         = new QLineEdit;
    lighting     = new QCheckBox("Blend with a lighting gradient");
    mirror       = new QCheckBox("Mirror the page (e.g. to view the bottom from below)");
    page_size    = new QComboBox;
    orientation  = new QComboBox;
    scale_to_fit = new QComboBox;
    background   = new ColourEdit("Document default", true);

    name->setPlaceholderText("Defaults to the name of the first layer");

    page_size   ->addItem("Document default");
    page_size   ->addItems(names::page_sizes);
    orientation ->addItem("Document default");
    orientation ->addItems(names::orientations);
    scale_to_fit->addItems({"Document default", "Yes", "No"});

    auto* form = new QFormLayout;
    form->addRow("Name:", name);
    form->addRow("",      lighting);
    form->addRow("",      mirror);

    auto* overrides_group  = new QGroupBox("Overrides");
    auto* overrides_layout = new QFormLayout(overrides_group);
    overrides_layout->addRow("Page size:",    page_size);
    overrides_layout->addRow("Orientation:",  orientation);
    overrides_layout->addRow("Scale to fit:", scale_to_fit);
    overrides_layout->addRow("Background:",   background);

    auto* layout = new QVBoxLayout(this);
    layout->addWidget(heading("Page"));
    layout->addLayout(form);
    layout->addWidget(overrides_group);
    layout->addWidget(note("Layers are drawn in order: the first at the bottom, the "
                           "last on top.  A page mirror applies to all its layers, "
                           "unless a layer overrides it."));
    layout->addStretch();

    connect(name, &QLineEdit::textEdited, this, &PageEditor::store);
    for(auto* check: {lighting, mirror})
        connect(check, &QCheckBox::toggled, this, &PageEditor::store);
    for(auto* combo: {page_size, orientation, scale_to_fit})
        connect(combo, &QComboBox::currentIndexChanged, this, &PageEditor::store);
    connect(background, &ColourEdit::changed, this, &PageEditor::store);
}
//------------------------------------------------------------------------------

void PageEditor::load(int index)
{
    this->index = index;
    const Page& page = context->job.pages[index];

    updating = true;

    name       ->setText   (page.name);
    lighting   ->setChecked(page.lighting);
    mirror     ->setChecked(page.mirror);
    page_size  ->setCurrentIndex(page.page_size  .isEmpty() ? 0 : page_size  ->findText(page.page_size));
    orientation->setCurrentIndex(page.orientation.isEmpty() ? 0 : orientation->findText(page.orientation));
    scale_to_fit->setCurrentIndex(!page.scale_to_fit ? 0 : *page.scale_to_fit ? 1 : 2);
    background ->set_colour(page.background);

    updating = false;
}
//------------------------------------------------------------------------------

void PageEditor::store()
{
    if(updating || index < 0) return;

    Page& page = context->job.pages[index];
    page.name        = name->text();
    page.lighting    = lighting->isChecked();
    page.mirror      = mirror->isChecked();
    page.page_size   = page_size  ->currentIndex() > 0 ? page_size  ->currentText() : "";
    page.orientation = orientation->currentIndex() > 0 ? orientation->currentText() : "";
    page.background  = background->colour();

    switch(scale_to_fit->currentIndex()){
        case 1:  page.scale_to_fit = true;         break;
        case 2:  page.scale_to_fit = false;        break;
        default: page.scale_to_fit = std::nullopt; break;
    }
    emit changed();
}
//------------------------------------------------------------------------------
// PageLayerEditor
//------------------------------------------------------------------------------

enum TextureItem{ TextureNone = 0, TexturePng = 1, TextureFirstBuiltIn = 2 };
//------------------------------------------------------------------------------

PageLayerEditor::PageLayerEditor(Context* context, QWidget* parent):
    QWidget(parent),
    context(context)
{
    source_kind  = new QComboBox;
    named_layer  = new QComboBox;
    file         = new FileEdit(context, FileEdit::Kind::Gerber);
    colour       = new ColourEdit("Default (black)", true);
    mirror       = new QComboBox;
    texture      = new QComboBox;
    texture_file = new FileEdit(context, FileEdit::Kind::Png);

    source_kind->addItems({"Gerber file", "Named layer"});
    mirror     ->addItems({"Same as the page", "Mirrored", "Not mirrored"});

    texture->addItem("None");
    texture->addItem("PNG file");
    texture->addItems(names::textures);

    auto* form = new QFormLayout;
    form->addRow("Source:",       source_kind);
    form->addRow("File:",         file);
    form->addRow("Named layer:",  named_layer);
    form->addRow("Colour:",       colour);
    form->addRow("Mirror:",       mirror);
    form->addRow("Texture:",      texture);
    form->addRow("Texture file:", texture_file);

    auto* layout = new QVBoxLayout(this);
    layout->addWidget(heading("Page layer"));
    layout->addLayout(form);
    layout->addWidget(note("Built-in mask and silk colours are 80% opaque, so the layers "
                           "below show through.  Textures are tinted by the layer colour; "
                           "a PNG texture must be 512 x 512 pixels."));
    layout->addStretch();

    connect(source_kind, &QComboBox::currentIndexChanged, this, [this](int index){
        show_source_kind();
        if(index == 1 && named_layer->currentIndex() < 0 && named_layer->count() > 0){
            bool was_updating = updating;
            updating = true;
            named_layer->setCurrentIndex(0);
            updating = was_updating;
        }
        store();
    });
    connect(named_layer,  &QComboBox::currentIndexChanged, this, &PageLayerEditor::store);
    connect(file,         &FileEdit::changed,              this, &PageLayerEditor::store);
    connect(colour,       &ColourEdit::changed,            this, &PageLayerEditor::store);
    connect(mirror,       &QComboBox::currentIndexChanged, this, &PageLayerEditor::store);
    connect(texture_file, &FileEdit::changed,              this, &PageLayerEditor::store);
    connect(texture,      &QComboBox::currentIndexChanged, this, [this]{
        texture_file->setEnabled(texture->currentIndex() == TexturePng);
        store();
    });
}
//------------------------------------------------------------------------------

PageLayer& PageLayerEditor::layer()
{
    return context->job.pages[page_index].layers[layer_index];
}
//------------------------------------------------------------------------------

void PageLayerEditor::show_source_kind()
{
    bool is_named = source_kind->currentIndex() == 1;
    file       ->setEnabled(!is_named);
    named_layer->setEnabled( is_named);
}
//------------------------------------------------------------------------------

void PageLayerEditor::load(int page_index, int layer_index)
{
    this->page_index  = page_index;
    this->layer_index = layer_index;
    const PageLayer& value = layer();

    updating = true;

    named_layer->clear();
    for(const auto& named: context->job.layers) named_layer->addItem(named.name);

    source_kind->setCurrentIndex(value.named ? 1 : 0);
    if(value.named){
        // Keep a reference to a layer that does not exist (yet), rather than
        // silently pointing it at another one
        if(named_layer->findText(value.source) < 0) named_layer->addItem(value.source);
        named_layer->setCurrentText(value.source);
        file->set_text("");
    }
    else{
        named_layer->setCurrentIndex(-1);
        file->set_text(value.source);
    }
    show_source_kind();

    colour->set_colour(value.colour);
    mirror->setCurrentIndex(int(value.mirror));

    if(value.texture.isEmpty()){
        texture->setCurrentIndex(TextureNone);
        texture_file->set_text("");
    }
    else if(value.texture.endsWith(".png", Qt::CaseInsensitive)){
        texture->setCurrentIndex(TexturePng);
        texture_file->set_text(value.texture);
    }
    else{
        int item = texture->findText(value.texture);
        if(item < 0){
            texture->addItem(value.texture);
            item = texture->count() - 1;
        }
        texture->setCurrentIndex(item);
        texture_file->set_text("");
    }
    texture_file->setEnabled(texture->currentIndex() == TexturePng);

    updating = false;
}
//------------------------------------------------------------------------------

void PageLayerEditor::store()
{
    if(updating || page_index < 0) return;

    PageLayer& value = layer();
    value.named  = source_kind->currentIndex() == 1;
    value.source = value.named ? named_layer->currentText() : file->text();
    value.colour = colour->colour();
    value.mirror = PageLayer::Mirror(mirror->currentIndex());

    switch(texture->currentIndex()){
        case TextureNone: value.texture.clear();               break;
        case TexturePng:  value.texture = texture_file->text(); break;
        default:          value.texture = texture->currentText(); break;
    }
    emit changed();
}
//------------------------------------------------------------------------------
