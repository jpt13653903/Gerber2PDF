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

#include "pdf/Pages.h"
using namespace pdf;
//------------------------------------------------------------------------------

#include "pdf/Page.h"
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
    dictionary.add_entry("Type", &type);
    dictionary.add_entry("Kids", &children);
    dictionary.add_entry("Count", &count);

    if(parent              ) dictionary.add_entry("Parent"     ,  parent    );
    if(media_box.has_area  ()) dictionary.add_entry("MediaBox" , &media_box );
    if(resources.get_count()) dictionary.add_entry("Resources", &resources);
}
//------------------------------------------------------------------------------

void Pages::set_parent(Pages* parent){
    Pages::parent = parent;
    update();
}
//------------------------------------------------------------------------------

void Pages::add_child(Pages* child){
    child->set_parent(this);
    count.value += child->count.value;
    children.add(child);
    update();
}
//------------------------------------------------------------------------------

void Pages::add_child(Page* page){
    page->set_parent(this);
    count.value++;
    children.add(page);
    update();
}
//------------------------------------------------------------------------------
