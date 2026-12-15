/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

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

