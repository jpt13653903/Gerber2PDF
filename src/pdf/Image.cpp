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

#include "Image.h"
using namespace pdf;
//------------------------------------------------------------------------------

Image::Image(const char* name){
    type       .set("XObject");
    subtype    .set("Image");
    colourSpace.set("DeviceRGB");
    interpolate.value = true;

    Image::name.set(name);

    bitsPerColour = 8;

    update();
}
//------------------------------------------------------------------------------

void Image::update(){
    dictionary.clear();
    dictionary.addEntry("Type"            , &type);
    dictionary.addEntry("Subtype"         , &subtype);
    dictionary.addEntry("Name"            , &name);
    dictionary.addEntry("Width"           , &width);
    dictionary.addEntry("Height"          , &height);
    dictionary.addEntry("ColorSpace"      , &colourSpace);
    dictionary.addEntry("BitsPerComponent", &bitsPerColour);
    dictionary.addEntry("Interpolate"     , &interpolate);
    dictionary.addEntry("Length"          , &length);

    if(!filter.empty())  dictionary.addEntry("Filter", &filter);
}
//------------------------------------------------------------------------------
