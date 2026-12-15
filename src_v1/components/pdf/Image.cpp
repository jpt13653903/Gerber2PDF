/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "pdf/Image.h"
using namespace pdf;
//------------------------------------------------------------------------------

Image::Image(const char* name){
    type       .set("XObject");
    subtype    .set("Image");
    colour_space.set("DeviceRGB");
    interpolate.value = true;

    Image::name.set(name);

    bits_per_colour = 8;

    update();
}
//------------------------------------------------------------------------------

void Image::update(){
    dictionary.clear();
    dictionary.add_entry("Type"            , &type);
    dictionary.add_entry("Subtype"         , &subtype);
    dictionary.add_entry("Name"            , &name);
    dictionary.add_entry("Width"           , &width);
    dictionary.add_entry("Height"          , &height);
    dictionary.add_entry("ColorSpace"      , &colour_space);
    dictionary.add_entry("BitsPerComponent", &bits_per_colour);
    dictionary.add_entry("Interpolate"     , &interpolate);
    dictionary.add_entry("Length"          , &length);

    if(!filter.empty())  dictionary.add_entry("Filter", &filter);
}
//------------------------------------------------------------------------------
