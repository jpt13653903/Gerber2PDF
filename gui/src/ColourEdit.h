/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
--------------------------------------------------------------------------------

Edits a Colour: not set (default), a built-in name, RGB(A) or CMYK(A).
------------------------------------------------------------------------------*/

#ifndef ColourEdit_h
#define ColourEdit_h
//------------------------------------------------------------------------------

#include <QColor>
#include <QIcon>
#include <QWidget>

#include "Job.h"

class QComboBox;
class QDoubleSpinBox;
class QPushButton;
//------------------------------------------------------------------------------

class ColourEdit: public QWidget{
    Q_OBJECT

    private:
        QComboBox*      mode;
        QComboBox*      named;
        QPushButton*    rgb_button;
        QWidget*        cmyk_widget;
        QDoubleSpinBox* cmyk[5];

        Colour value;
        bool   updating = false;

        void show_value();
        void show_mode(int index);
        void mode_changed(int index);
        void pick_rgb();

    public:
        // "none_label" describes what happens when no colour is set, e.g.
        // "Default (black)".  Built-in names can be disabled, because the
        // global background does not accept them.
        ColourEdit(const QString& none_label, bool allow_named, QWidget* parent = nullptr);

        void   set_colour(const Colour& colour);
        Colour colour() const { return value; }

        // Built-in colour names, and their appearance
        static const QStringList& names();
        static QColor to_qcolor(const Colour& colour);
        static QIcon  swatch(const QColor& colour);

    signals:
        void changed();
};
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------
