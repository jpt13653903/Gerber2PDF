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

#include "Resources.h"
#include "Form.h"
using namespace pdf;
//------------------------------------------------------------------------------

Resources::Resources(){
    indent = 1;
    extGState.oneLine = true;
    xObjects .oneLine = true;
    fonts    .oneLine = true;
}
//------------------------------------------------------------------------------

void Resources::update(){
    clear();
    if(fonts    .getCount()) addEntry("Font"     , &fonts);
    if(xObjects .getCount()) addEntry("XObject"  , &xObjects);
    if(extGState.getCount()) addEntry("ExtGState", &extGState);
}
//------------------------------------------------------------------------------

void Resources::addFont(Font* font){
    fonts.addEntry(font->name.get(), font);
    update();
}
//------------------------------------------------------------------------------

void Resources::addForm(Form* form){
    xObjects.addEntry(form->name.get(), form);
    update();
}
//------------------------------------------------------------------------------

void Resources::addImage(Image* image){
    xObjects.addEntry(image->name.get(), image);
    update();
}
//------------------------------------------------------------------------------

void Resources::addOpaque(Opaque* opaque){
    extGState.addEntry(opaque->name.get(), opaque);
    update();
}
//------------------------------------------------------------------------------

