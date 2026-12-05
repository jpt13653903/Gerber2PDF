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

    setFont(Times_Roman);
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

void Font::setFont(FONT font){
    switch(font){
        case Times_Roman:
            baseFont.set("Times-Roman");
            break;
        case Times_Bold:
            baseFont.set("Times-Bold");
            break;
        case Times_Italic:
            baseFont.set("Times-Italic");
            break;
        case Times_BoldItalic:
            baseFont.set("Times-BoldItalic");
            break;

        case Helvetica:
            baseFont.set("Helvetica");
            break;
        case Helvetica_Bold:
            baseFont.set("Helvetica-Bold");
            break;
        case Helvetica_Oblique:
            baseFont.set("Helvetica-Oblique");
            break;
        case Helvetica_BoldOblique:
            baseFont.set("Helvetica-BoldOblique");
            break;

        case Courier:
            baseFont.set("Courier");
            break;
        case Courier_Bold:
            baseFont.set("Courier-Bold");
            break;
        case Courier_Oblique:
            baseFont.set("Courier-Oblique");
            break;
        case Courier_BoldOblique:
            baseFont.set("Courier-BoldOblique");
            break;

        case Symbol:
            baseFont.set("Symbol");
            winANSI = false;
            break;
        case ZapfDingbats:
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
