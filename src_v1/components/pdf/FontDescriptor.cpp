/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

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
