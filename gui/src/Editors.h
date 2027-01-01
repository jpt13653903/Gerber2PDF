/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
--------------------------------------------------------------------------------

Property editors, one per kind of tree node.  Each edits the job in place and
emits "changed" after every edit.
------------------------------------------------------------------------------*/

#ifndef Editors_h
#define Editors_h
//------------------------------------------------------------------------------

#include <QWidget>

#include "Job.h"

class QCheckBox;
class QComboBox;
class QLineEdit;
class QTableWidget;

class ColourEdit;
//------------------------------------------------------------------------------

// The job being edited and where its file lives
struct Context{
    Job     job;
    QString job_path; // empty until the job is saved

    QString base_dir() const;

    // A path as it should appear in the job file: relative to the job file if
    // it has been saved, otherwise absolute
    QString to_job_path(const QString& absolute) const;

    // The absolute path of a path from the job file
    QString to_absolute(const QString& job_path) const;
};
//------------------------------------------------------------------------------

// A line edit with a "..." button that opens a file dialog
class FileEdit: public QWidget{
    Q_OBJECT

    public:
        enum class Kind{ Gerber, Png, OutputPdf };

    private:
        Context*   context;
        Kind       kind;
        QLineEdit* edit;

        void browse();

    public:
        FileEdit(Context* context, Kind kind, QWidget* parent = nullptr);

        QString text() const;
        void    set_text(const QString& text);

    signals:
        void changed(const QString& text);
};
//------------------------------------------------------------------------------

class DocumentEditor: public QWidget{
    Q_OBJECT

    private:
        Context* context;
        bool     updating = false;

        FileEdit*   output;
        QLineEdit*  title;
        QLineEdit*  author;
        QLineEdit*  subject;
        QLineEdit*  keywords;
        QCheckBox*  warnings;
        QCheckBox*  cmyk;
        QCheckBox*  name_is_filename;
        QComboBox*  page_size;
        QComboBox*  orientation;
        QCheckBox*  scale_to_fit;
        ColourEdit* background;

        void store();

    public:
        explicit DocumentEditor(Context* context, QWidget* parent = nullptr);
        void load();

    signals:
        void changed();
};
//------------------------------------------------------------------------------

class NamedLayerEditor: public QWidget{
    Q_OBJECT

    private:
        Context*      context;
        int           index    = -1;
        bool          updating = false;

        QLineEdit*    name;
        QTableWidget* steps;

        NamedLayer& layer();
        void fill_table();
        void add_step();
        void remove_step();
        void move_step(int offset);

    public:
        explicit NamedLayerEditor(Context* context, QWidget* parent = nullptr);
        void load(int index);

    signals:
        void changed();
        void renamed(const QString& old_name, const QString& new_name);
};
//------------------------------------------------------------------------------

class PageEditor: public QWidget{
    Q_OBJECT

    private:
        Context*    context;
        int         index    = -1;
        bool        updating = false;

        QLineEdit*  name;
        QCheckBox*  lighting;
        QCheckBox*  mirror;
        QComboBox*  page_size;
        QComboBox*  orientation;
        QComboBox*  scale_to_fit;
        ColourEdit* background;

        void store();

    public:
        explicit PageEditor(Context* context, QWidget* parent = nullptr);
        void load(int index);

    signals:
        void changed();
};
//------------------------------------------------------------------------------

class PageLayerEditor: public QWidget{
    Q_OBJECT

    private:
        Context*    context;
        int         page_index  = -1;
        int         layer_index = -1;
        bool        updating    = false;

        QComboBox*  source_kind;
        QComboBox*  named_layer;
        FileEdit*   file;
        ColourEdit* colour;
        QComboBox*  mirror;
        QComboBox*  texture;
        FileEdit*   texture_file;

        PageLayer& layer();
        void store();
        void show_source_kind();

    public:
        explicit PageLayerEditor(Context* context, QWidget* parent = nullptr);
        void load(int page_index, int layer_index);

    signals:
        void changed();
};
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------
