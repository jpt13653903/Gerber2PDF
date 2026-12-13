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

#include "pdf/Resources.h"
using namespace pdf;
//------------------------------------------------------------------------------

#include "pdf/Form.h"
#include "pdf/Image.h"
#include "pdf/Opaque.h"
//------------------------------------------------------------------------------

Resources::Resources(){
    indent = 1;
    ext_gstate.one_line = true;
    x_objects .one_line = true;
    fonts     .one_line = true;
}
//------------------------------------------------------------------------------

void Resources::update(){
    clear();
    if(fonts     .get_count()) add_entry("Font"     , &fonts);
    if(x_objects .get_count()) add_entry("XObject"  , &x_objects);
    if(ext_gstate.get_count()) add_entry("ExtGState", &ext_gstate);
}
//------------------------------------------------------------------------------

void Resources::add_font(Font* font){
    fonts.add_entry(font->name.get(), font);
    update();
}
//------------------------------------------------------------------------------

void Resources::add_form(Form* form){
    x_objects.add_entry(form->name.get(), form);
    update();
}
//------------------------------------------------------------------------------

void Resources::add_image(Image* image){
    x_objects.add_entry(image->name.get(), image);
    update();
}
//------------------------------------------------------------------------------

void Resources::add_opaque(Opaque* opaque){
    ext_gstate.add_entry(opaque->name.get(), opaque);
    update();
}
//------------------------------------------------------------------------------

