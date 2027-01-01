/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "ColourEdit.h"
//------------------------------------------------------------------------------

#include <QColorDialog>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QPainter>
#include <QPushButton>
#include <QStandardItemModel>
//------------------------------------------------------------------------------

namespace{
    struct NamedColour{
        const char* name;
        double r, g, b, a;
    };

    // Keep in step with the table in src/gerber2pdf.cpp
    const NamedColour named_colours[] = {
        {"black",         0,     0,     0,     1.0},
        {"white",         1,     1,     1,     1.0},
        {"base_fr4",      0.769, 0.698, 0.439, 1.0},
        {"base_rogers",   0.871, 0.839, 0.745, 1.0},
        {"copper",        0.588, 0.353, 0.196, 1.0},
        {"mask_green",    0.063, 0.365, 0.184, 0.8},
        {"mask_purple",   0.251, 0.082, 0.478, 0.8},
        {"mask_red",      0.667, 0.071, 0.110, 0.8},
        {"mask_yellow",   0.910, 0.780, 0.086, 0.8},
        {"mask_blue",     0.078, 0.243, 0.675, 0.8},
        {"mask_white",    0.976, 0.973, 0.961, 0.8},
        {"mask_black",    0.016, 0.016, 0.035, 0.8},
        {"silk_white",    0.961, 0.961, 0.941, 0.8},
        {"silk_black",    0.078, 0.078, 0.078, 0.8},
        {"silk_yellow",   0.941, 0.784, 0.118, 0.8},
        {"silk_red",      0.784, 0.118, 0.118, 0.8},
        {"silk_blue",     0.118, 0.314, 0.745, 0.8},
        {"silk_green",    0.157, 0.588, 0.235, 0.8},
        {"silk_grey",     0.549, 0.549, 0.549, 0.8},
        {"silk_metallic", 0.784, 0.784, 0.804, 0.8},
        {"finish_osp",    0.855, 0.541, 0.404, 1.0},
        {"finish_hasl",   0.753, 0.753, 0.753, 1.0},
        {"finish_silver", 0.784, 0.784, 0.804, 1.0},
        {"finish_enig",   0.831, 0.686, 0.216, 1.0},
    };

    enum Mode{ ModeNone, ModeNamed, ModeRgb, ModeCmyk };
}
//------------------------------------------------------------------------------

const QStringList& ColourEdit::names()
{
    static QStringList result;
    if(result.isEmpty()){
        for(const auto& colour: named_colours) result << colour.name;
    }
    return result;
}
//------------------------------------------------------------------------------

QColor ColourEdit::to_qcolor(const Colour& colour)
{
    const auto& v = colour.values;

    switch(colour.kind){
        case Colour::Kind::Named:
            for(const auto& named: named_colours){
                if(colour.name == named.name)
                    return QColor::fromRgbF(named.r, named.g, named.b, named.a);
            }
            return QColor();

        case Colour::Kind::Rgb:
            if(v.size() < 4) return QColor();
            return QColor(int(v[0]), int(v[1]), int(v[2]), int(v[3]));

        case Colour::Kind::Cmyk:
            if(v.size() < 5) return QColor();
            return QColor::fromCmykF(v[0]/100, v[1]/100, v[2]/100, v[3]/100, v[4]/100);

        default:
            return QColor(0, 0, 0);
    }
}
//------------------------------------------------------------------------------

// A small swatch, drawn over a checkerboard so that transparency shows
QIcon ColourEdit::swatch(const QColor& colour)
{
    QPixmap pixmap(32, 16);
    pixmap.fill(Qt::white);

    QPainter painter(&pixmap);
    for(int y = 0; y < 16; y += 4){
        for(int x = (y/4 % 2)*4; x < 32; x += 8)
            painter.fillRect(x, y, 4, 4, QColor(204, 204, 204));
    }
    if(colour.isValid()) painter.fillRect(pixmap.rect(), colour);
    painter.setPen(QColor(128, 128, 128));
    painter.drawRect(pixmap.rect().adjusted(0, 0, -1, -1));

    return QIcon(pixmap);
}
//------------------------------------------------------------------------------

ColourEdit::ColourEdit(const QString& none_label, bool allow_named, QWidget* parent):
    QWidget(parent)
{
    mode = new QComboBox;
    mode->addItem(none_label);
    mode->addItem("Built-in");
    mode->addItem("RGB");
    mode->addItem("CMYK");

    if(!allow_named){
        // Disable rather than remove, so that the indices stay the same
        auto* model = qobject_cast<QStandardItemModel*>(mode->model());
        if(model) model->item(ModeNamed)->setEnabled(false);
    }

    named = new QComboBox;
    for(const auto& colour: named_colours){
        named->addItem(swatch(QColor::fromRgbF(colour.r, colour.g, colour.b, colour.a)),
                       colour.name);
    }

    rgb_button = new QPushButton;
    rgb_button->setIconSize(QSize(32, 16));

    cmyk_widget = new QWidget;
    auto* cmyk_layout = new QHBoxLayout(cmyk_widget);
    cmyk_layout->setContentsMargins(0, 0, 0, 0);
    const char* labels[] = {"C", "M", "Y", "K", "A"};
    for(int n = 0; n < 5; n++){
        cmyk[n] = new QDoubleSpinBox;
        cmyk[n]->setRange(0, 100);
        cmyk[n]->setDecimals(1);
        cmyk[n]->setToolTip(QString("%1, 0 to 100").arg(labels[n]));
        cmyk_layout->addWidget(new QLabel(labels[n]));
        cmyk_layout->addWidget(cmyk[n]);

        connect(cmyk[n], &QDoubleSpinBox::valueChanged, this, [this]{
            if(updating) return;
            value.kind = Colour::Kind::Cmyk;
            value.values.clear();
            for(auto* spin: cmyk) value.values << spin->value();
            emit changed();
        });
    }

    // Only the widget for the current mode is visible
    auto* layout = new QHBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(mode);
    layout->addWidget(named,       1);
    layout->addWidget(rgb_button,  1);
    layout->addWidget(cmyk_widget, 1);
    layout->addStretch();

    connect(mode, &QComboBox::currentIndexChanged, this, &ColourEdit::mode_changed);
    connect(rgb_button, &QPushButton::clicked, this, &ColourEdit::pick_rgb);
    connect(named, &QComboBox::currentIndexChanged, this, [this]{
        if(updating) return;
        value.kind = Colour::Kind::Named;
        value.name = named->currentText();
        emit changed();
    });

    show_value();
}
//------------------------------------------------------------------------------

void ColourEdit::set_colour(const Colour& colour)
{
    value = colour;
    show_value();
}
//------------------------------------------------------------------------------

void ColourEdit::show_value()
{
    updating = true;

    switch(value.kind){
        case Colour::Kind::Named:
            mode->setCurrentIndex(ModeNamed);
            named->setCurrentText(value.name);
            break;

        case Colour::Kind::Rgb:{
            mode->setCurrentIndex(ModeRgb);
            QColor colour = to_qcolor(value);
            rgb_button->setIcon(swatch(colour));
            rgb_button->setText(QString(" %1, %2, %3, %4")
                .arg(colour.red()).arg(colour.green()).arg(colour.blue()).arg(colour.alpha()));
            break;
        }

        case Colour::Kind::Cmyk:
            mode->setCurrentIndex(ModeCmyk);
            for(int n = 0; n < 5; n++)
                cmyk[n]->setValue(n < value.values.size() ? value.values[n] : 100);
            break;

        default:
            mode->setCurrentIndex(ModeNone);
            break;
    }
    show_mode(mode->currentIndex());

    updating = false;
}
//------------------------------------------------------------------------------

// Switching mode starts from the nearest equivalent of the current colour
void ColourEdit::show_mode(int index)
{
    named      ->setVisible(index == ModeNamed);
    rgb_button ->setVisible(index == ModeRgb);
    cmyk_widget->setVisible(index == ModeCmyk);
}
//------------------------------------------------------------------------------

void ColourEdit::mode_changed(int index)
{
    show_mode(index);
    if(updating) return;

    QColor current = to_qcolor(value);
    if(!current.isValid()) current = Qt::black;

    switch(index){
        case ModeNamed:
            value.kind = Colour::Kind::Named;
            value.name = named->currentText();
            break;

        case ModeRgb:
            value.kind   = Colour::Kind::Rgb;
            value.values = {double(current.red()), double(current.green()),
                            double(current.blue()), double(current.alpha())};
            break;

        case ModeCmyk:{
            QColor c = current.toCmyk();
            value.kind   = Colour::Kind::Cmyk;
            value.values = {c.cyanF()*100, c.magentaF()*100, c.yellowF()*100,
                            c.blackF()*100, c.alphaF()*100};
            break;
        }

        default:
            value = Colour();
            break;
    }
    show_value();
    emit changed();
}
//------------------------------------------------------------------------------

void ColourEdit::pick_rgb()
{
    QColor colour = QColorDialog::getColor(to_qcolor(value), this, "Choose a colour",
                                           QColorDialog::ShowAlphaChannel);
    if(!colour.isValid()) return;

    value.kind   = Colour::Kind::Rgb;
    value.values = {double(colour.red()), double(colour.green()),
                    double(colour.blue()), double(colour.alpha())};
    show_value();
    emit changed();
}
//------------------------------------------------------------------------------
