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

#include "pdf/FontDescriptor.h"
using namespace pdf;
//------------------------------------------------------------------------------

FontDescriptor::FontDescriptor(){
    type.set("FontDescriptor");
    flags = 0x4; // Symbolic

    object = &dictionary;

    dictionary.add_entry("Type"       , &type);
    dictionary.add_entry("Flags"      , &flags);
    dictionary.add_entry("StemV"      , &stem_v);
    dictionary.add_entry("Ascent"     , &ascent);
    dictionary.add_entry("Descent"    , &descent);
    dictionary.add_entry("XHeight"    , &x_height);
    dictionary.add_entry("FontName"   , &font_name);
    dictionary.add_entry("FontBBox"   , &font_bbox);
    dictionary.add_entry("FontFile"   , &font_file);
    dictionary.add_entry("CapHeight"  , &cap_height);
    dictionary.add_entry("ItalicAngle", &italic_angle);
}
//------------------------------------------------------------------------------

void FontDescriptor::load_metrics(FontMetrics* metrics){
    if(!metrics) return;

    font_name.set(metrics->font_name);

    font_bbox.set(
        metrics->box.left,
        metrics->box.bottom,
        metrics->box.right,
        metrics->box.top
    );

    ascent     = metrics->box.top;
    descent    = metrics->box.bottom;
    cap_height = metrics->height('M');
    x_height   = metrics->height('x');
}
//------------------------------------------------------------------------------
