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

#include "FontDescriptor.h"
using namespace pdf;
//------------------------------------------------------------------------------

FontDescriptor::FontDescriptor(){
    type.set("FontDescriptor");
    flags = 0x4; // Symbolic

    object = &dictionary;

    dictionary.addEntry("Type"       , &type);
    dictionary.addEntry("Flags"      , &flags);
    dictionary.addEntry("StemV"      , &stemV);
    dictionary.addEntry("Ascent"     , &ascent);
    dictionary.addEntry("Descent"    , &descent);
    dictionary.addEntry("XHeight"    , &xHeight);
    dictionary.addEntry("FontName"   , &fontName);
    dictionary.addEntry("FontBBox"   , &fontBBox);
    dictionary.addEntry("FontFile"   , &fontFile);
    dictionary.addEntry("CapHeight"  , &capHeight);
    dictionary.addEntry("ItalicAngle", &italicAngle);
}
//------------------------------------------------------------------------------

void FontDescriptor::loadMetrics(FontMetrics* metrics){
    if(!metrics) return;

    fontName.set(metrics->fontName);

    fontBBox.set(
        metrics->box.left,
        metrics->box.bottom,
        metrics->box.right,
        metrics->box.top
    );

    ascent    = metrics->box.top;
    descent   = metrics->box.bottom;
    capHeight = metrics->height('M');
    xHeight   = metrics->height('x');
}
//------------------------------------------------------------------------------
