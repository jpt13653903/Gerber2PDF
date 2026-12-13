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
