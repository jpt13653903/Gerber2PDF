/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef MainWindow_h
#define MainWindow_h
//------------------------------------------------------------------------------

#include <QDateTime>
#include <QMainWindow>
#include <QProcess>

#include "Editors.h"

class QAction;
class QLabel;
class QPlainTextEdit;
class QStackedWidget;
class QTabWidget;
class QTimer;
class QTreeWidget;
class QTreeWidgetItem;

#ifdef HAVE_QTPDF
    class QBuffer;
    class QPdfDocument;
    class QPdfView;
#endif
//------------------------------------------------------------------------------

class MainWindow: public QMainWindow{
    Q_OBJECT

    private: // Types
        enum class Node{ Document, LayersGroup, Layer, PagesGroup, Page, PageLayer };
    //--------------------------------------------------------------------------

    private: // State
        Context context;
        bool    modified       = false;
        bool    warn_on_save   = false; // the opened file had comments or anchors

        QProcess  process;
        QDateTime process_start;
    //--------------------------------------------------------------------------

    private: // Widgets
        QTreeWidget*      tree;
        QStackedWidget*   editors;
        QWidget*          empty_editor;
        DocumentEditor*   document_editor;
        NamedLayerEditor* layer_editor;
        PageEditor*       page_editor;
        PageLayerEditor*  page_layer_editor;

        QTabWidget*       tabs;
        QPlainTextEdit*   yaml_view;
        QPlainTextEdit*   log;
        QWidget*          preview;
        QTimer*           yaml_timer;

        #ifdef HAVE_QTPDF
            QBuffer*      pdf_buffer; // the preview reads from memory, so it
            QPdfDocument* pdf_document; // never locks the file the CLI writes
            QPdfView*     pdf_view;
        #endif

        QAction* add_layer_to_page_action;
        QAction* remove_action;
        QAction* move_up_action;
        QAction* move_down_action;
        QAction* generate_action;
    //--------------------------------------------------------------------------

    private: // Set-up
        void create_actions();
        void create_widgets();
    //--------------------------------------------------------------------------

    private: // Tree
        static Node node_type(const QTreeWidgetItem* item);
        static int  node_index(const QTreeWidgetItem* item, int which = 0);

        void rebuild_tree(Node select = Node::Document, int a = -1, int b = -1);
        void update_item_text(QTreeWidgetItem* item);
        void selection_changed();
        void update_actions();
    //--------------------------------------------------------------------------

    private: // Editing
        void job_changed();
        void layer_renamed(const QString& old_name, const QString& new_name);

        void add_page();
        void add_pages_from_files();
        void add_layer_to_page();
        void add_named_layer();
        void remove_selected();
        void move_selected(int offset);
    //--------------------------------------------------------------------------

    private: // Files
        void update_title();
        bool maybe_save();
        bool save_to(const QString& path);
        void load_job(const QString& path);

        void file_new();
        void file_open();
        bool file_save();
        bool file_save_as();
    //--------------------------------------------------------------------------

    private: // Running the CLI
        QString find_cli() const;
        void    locate_cli();
        QString output_pdf() const;

        void generate();
        void process_output();
        void process_finished(int exit_code, QProcess::ExitStatus status);
        void show_pdf(const QString& path);
        void open_pdf_externally();
    //--------------------------------------------------------------------------

    protected:
        void closeEvent(QCloseEvent* event) override;
    //--------------------------------------------------------------------------

    public:
        MainWindow();

        // Opens a job file given on the command line
        void open(const QString& path);
};
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------
