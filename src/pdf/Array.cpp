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

#include "pdf/Array.h"
using namespace pdf;
//------------------------------------------------------------------------------

Array::Array(){
    first = 0;
    last  = 0;
    count = 0;
}
//------------------------------------------------------------------------------

Array::~Array(){
    clear();
}
//------------------------------------------------------------------------------

void Array::clear(){
    while(first){
        last  = first;
        first = first->next;
        delete last;
    }
    last  = 0;
    count = 0;
}
//------------------------------------------------------------------------------

void Array::add(Object* object){
    Element* temp;

    temp = new Element;
    temp->object = object;
    temp->next   = 0;

    if(first){
        last->next = temp;
    }else{
        first = temp;
    }
    last = temp;

    count++;
}
//------------------------------------------------------------------------------

int Array::get_count(){
    return count;
}
//------------------------------------------------------------------------------

int Array::get_length(){
    int r = 2;
    Element* temp = first;

    while(temp){
        if(r > 2) r++; // No space before the first element
        r += temp->object->get_length();
        temp = temp->next;
    }

    return r;
}
//------------------------------------------------------------------------------

int Array::get_output(char* buffer){
    int      i    = 0;
    Element* temp = first;

    buffer[i++] = '[';
    while(temp){
        if(i > 1) buffer[i++] = ' ';
        i   += temp->object->get_output(buffer + i);
        temp = temp->next;
    }
    buffer[i++] = ']';

    return i;
}
//------------------------------------------------------------------------------

