/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "pdf/Font.h"
using namespace pdf;
//------------------------------------------------------------------------------

Font::Font(const char* name){
    object = &dictionary;

    win_ansi = false;

    type    .set("Font");
    subtype .set("Type1");
    encoding.set("WinAnsiEncoding");

    Font::name.set(name);

    set_font(StandardFont::TimesRoman);
}
//------------------------------------------------------------------------------

void Font::update(){
    dictionary.clear();
    dictionary.add_entry("Type"    , &type);
    dictionary.add_entry("Subtype" , &subtype);
    dictionary.add_entry("BaseFont", &base_font);

    if(win_ansi) dictionary.add_entry("Encoding", &encoding);
}
//------------------------------------------------------------------------------

void Font::set_font(StandardFont font){
    switch(font){
        case StandardFont::TimesRoman:
            base_font.set("Times-Roman");
            break;
        case StandardFont::TimesBold:
            base_font.set("Times-Bold");
            break;
        case StandardFont::TimesItalic:
            base_font.set("Times-Italic");
            break;
        case StandardFont::TimesBoldItalic:
            base_font.set("Times-BoldItalic");
            break;

        case StandardFont::Helvetica:
            base_font.set("Helvetica");
            break;
        case StandardFont::HelveticaBold:
            base_font.set("Helvetica-Bold");
            break;
        case StandardFont::HelveticaOblique:
            base_font.set("Helvetica-Oblique");
            break;
        case StandardFont::HelveticaBoldOblique:
            base_font.set("Helvetica-BoldOblique");
            break;

        case StandardFont::Courier:
            base_font.set("Courier");
            break;
        case StandardFont::CourierBold:
            base_font.set("Courier-Bold");
            break;
        case StandardFont::CourierOblique:
            base_font.set("Courier-Oblique");
            break;
        case StandardFont::CourierBoldOblique:
            base_font.set("Courier-BoldOblique");
            break;

        case StandardFont::Symbol:
            base_font.set("Symbol");
            win_ansi = false;
            break;
        case StandardFont::ZapfDingbats:
            base_font.set("ZapfDingbats");
            win_ansi = false;
            break;
        default:
            base_font.set("Times-Roman");
            break;
    }

    update();
}
//------------------------------------------------------------------------------

void Font::set_win_ansi(){
    win_ansi = true;
    metrics.set_win_ansi();
    update();
}
//------------------------------------------------------------------------------
