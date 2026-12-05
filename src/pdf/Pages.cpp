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

#include "Pages.h"
using namespace pdf;
//------------------------------------------------------------------------------

Pages::Pages(){
    object = &dictionary;
    type.set("Pages");

    parent    = 0;
    update();
}
//------------------------------------------------------------------------------

void Pages::update(){
    dictionary.clear();
    dictionary.addEntry("Type", &type);
    dictionary.addEntry("Kids", &children);
    dictionary.addEntry("Count", &count);

    if(parent              ) dictionary.addEntry("Parent"   ,  parent   );
    if(mediaBox.hasArea  ()) dictionary.addEntry("MediaBox" , &mediaBox );
    if(resources.getCount()) dictionary.addEntry("Resources", &resources);
}
//------------------------------------------------------------------------------

void Pages::setParent(Pages* parent){
    Pages::parent = parent;
    update();
}
//------------------------------------------------------------------------------

void Pages::addChild(Pages* child){
    child->setParent(this);
    count.value += child->count.value;
    children.add(child);
    update();
}
//------------------------------------------------------------------------------

void Pages::addChild(Page* page){
    page->setParent(this);
    count.value++;
    children.add(page);
    update();
}
//------------------------------------------------------------------------------
