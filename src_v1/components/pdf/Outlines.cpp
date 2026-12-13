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

    }else{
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
