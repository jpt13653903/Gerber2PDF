//==============================================================================
// Copyright (C) John-Philip Taylor
// jpt13653903@gmail.com
//
// This file is part of a library
//
// This file is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <http://www.gnu.org/licenses/>
//==============================================================================

#include "Font.h"
using namespace pdf;
//------------------------------------------------------------------------------

Font::Font(const char* name){
    object = &dictionary;

    winANSI = false;

    type    .set("Font");
    subtype .set("Type1");
    encoding.set("WinAnsiEncoding");

    Font::name.set(name);

    setFont(StandardFont::TimesRoman);
}
//------------------------------------------------------------------------------

void Font::update(){
    dictionary.clear();
    dictionary.addEntry("Type"    , &type);
    dictionary.addEntry("Subtype" , &subtype);
    dictionary.addEntry("BaseFont", &baseFont);

    if(winANSI) dictionary.addEntry("Encoding", &encoding);
}
//------------------------------------------------------------------------------

void Font::setFont(StandardFont font){
    switch(font){
        case StandardFont::TimesRoman:
            baseFont.set("Times-Roman");
            break;
        case StandardFont::TimesBold:
            baseFont.set("Times-Bold");
            break;
        case StandardFont::TimesItalic:
            baseFont.set("Times-Italic");
            break;
        case StandardFont::TimesBoldItalic:
            baseFont.set("Times-BoldItalic");
            break;

        case StandardFont::Helvetica:
            baseFont.set("Helvetica");
            break;
        case StandardFont::HelveticaBold:
            baseFont.set("Helvetica-Bold");
            break;
        case StandardFont::HelveticaOblique:
            baseFont.set("Helvetica-Oblique");
            break;
        case StandardFont::HelveticaBoldOblique:
            baseFont.set("Helvetica-BoldOblique");
            break;

        case StandardFont::Courier:
            baseFont.set("Courier");
            break;
        case StandardFont::CourierBold:
            baseFont.set("Courier-Bold");
            break;
        case StandardFont::CourierOblique:
            baseFont.set("Courier-Oblique");
            break;
        case StandardFont::CourierBoldOblique:
            baseFont.set("Courier-BoldOblique");
            break;

        case StandardFont::Symbol:
            baseFont.set("Symbol");
            winANSI = false;
            break;
        case StandardFont::ZapfDingbats:
            baseFont.set("ZapfDingbats");
            winANSI = false;
            break;
        default:
            baseFont.set("Times-Roman");
            break;
    }

    update();
}
//------------------------------------------------------------------------------

void Font::setWinANSI(){
    winANSI = true;
    metrics.setWinANSI();
    update();
}
//------------------------------------------------------------------------------
