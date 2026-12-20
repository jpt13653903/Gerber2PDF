/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "pdf/Outlines.h"
using namespace pdf;
//------------------------------------------------------------------------------

#include "pdf/OutlineItems.h"
//------------------------------------------------------------------------------

Outlines::Outlines(){
    object = &dictionary;

    type.set("Outlines");
    parent = 0;
    next   = 0;
    prev   = 0;
    first  = 0;
    last   = 0;
    count  = 0;

    update();
}
//------------------------------------------------------------------------------

void Outlines::update(){
    dictionary.clear();
    dictionary.add_entry("Type" , &type);

    if(last ) dictionary.add_entry("Last" ,  last);
    if(first) dictionary.add_entry("First",  first);
}
//------------------------------------------------------------------------------

void Outlines::add_child(OutlineItems* child){
    child->parent = this;

    if(last){
        child->next = 0;
        child->prev = last;
        last ->next = child;

    ((Outlines*)last)->update();
    }
    else{
        child->next = 0;
        child->prev = 0;
        first       = child;
    }

    last = child;

    count.value--;

    ((Outlines*)child)->update();
    update();
}
//------------------------------------------------------------------------------
