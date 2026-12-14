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

#include "pdf/Dictionary.h"
using namespace pdf;
//------------------------------------------------------------------------------

Dictionary::Dictionary(){
    first    = last = 0;
    count    = 0;
    one_line = false;
    indent   = 0;
}
//------------------------------------------------------------------------------

Dictionary::~Dictionary(){
    clear();
}
//------------------------------------------------------------------------------

void Dictionary::clear(){
    while(first){
        last  = first;
        first = first->next;
        delete last;
    }
    last  = 0;
    count = 0;
}
//------------------------------------------------------------------------------

void Dictionary::add_entry(const char* property, Object* value){
    // Search for duplicates
    Element* temp = first;
    while(temp){
        if(temp->property.equivalent(property)){
            temp->value = value;
            return;
        }
        temp = temp->next;
    }

    // Otherwise, add new entry
    temp = new Element;

    temp->property.set(property);
    temp->value = value;
    temp->next  = 0;

    if(last) last->next = temp;
    else     first      = temp;
    last = temp;

    count++;
}
//------------------------------------------------------------------------------

int Dictionary::get_count(){
    return count;
}
//------------------------------------------------------------------------------

int Dictionary::get_length(){
    int      r    = 2;
    Element* temp = first;

    while(temp){
        if(one_line || temp->property.equal("Subtype")){
            if(r > 2) r++; // Space between entries
        }else{
            r += indent+2; // Newline and indent
        }
        r += temp->property.get_length();
        r ++; // Space
        r += temp->value  ->get_length();
        temp = temp->next;
    }
    if(!one_line) r += indent+1; // Newline and Indent
    r += 2;

    return r;
}
//------------------------------------------------------------------------------

int Dictionary::get_output(char* buffer){
    int      j;
    int      i    = 0;
    Element* temp = first;

    buffer[i++] = '<';
    buffer[i++] = '<';

    while(temp){
        if(one_line || temp->property.equal("Subtype")){
            if(i > 2) buffer[i++] = ' ';
        }else{
            buffer[i++] = '\n';
            for(j = 0; j <= indent; j++) buffer[i++] = ' ';
        }
        i   += temp->property.get_output(buffer + i);
        buffer[i++] = ' ';
        i   += temp->value->get_output(buffer + i);
        temp = temp->next;
    }

    if(!one_line){
        buffer[i++] = '\n';
        for(j = 0; j < indent; j++) buffer[i++] = ' ';
    }
    buffer[i++] = '>';
    buffer[i++] = '>';

    return i;
}
//------------------------------------------------------------------------------

