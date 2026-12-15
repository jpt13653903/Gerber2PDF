/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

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
