/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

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
    }
    else{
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

