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

#include "pdf/Stream.h"
using namespace pdf;
//------------------------------------------------------------------------------

Stream::Stream(){
    object      = &dictionary;
    length      = 0;
    buffer      = new unsigned char[1];
    buffer_size = 1;
    update();
}
//------------------------------------------------------------------------------

void Stream::update(){
    dictionary.clear();
    dictionary.add_entry("Length", &length);

    if(!filter.empty())  dictionary.add_entry("Filter", &filter);
}
//------------------------------------------------------------------------------

void Stream::deflate(){
    unsigned char* temp = buffer;
    unsigned       L    = length.value;

    if(!filter.empty()) return;

    buffer = zlib.deflate(temp, &L);

    delete[] temp;
    buffer_size = L;
    length      = L;

    filter.set("FlateDecode");
    update();
}
//------------------------------------------------------------------------------

void Stream::inflate(){
    unsigned char* temp = buffer;
    unsigned       L    = length.value;

    if(filter.empty()) return;

    buffer = zlib.inflate(temp, &L);
    delete[] temp;
    buffer_size = L;
    length      = L;

    filter.set("");
    update();
}
//------------------------------------------------------------------------------

void Stream::add_binary(const unsigned char* buffer, unsigned length){
    unsigned       j, l;
    unsigned char* temp;

    l = Stream::length.value;

    if(l + length > buffer_size){
        while(l + length > buffer_size) buffer_size <<= 1;
        temp = new unsigned char[buffer_size];
        for(j = 0; j < l; j++){
            temp[j] = Stream::buffer[j];
        }
        delete[] Stream::buffer;
        Stream::buffer = temp;
    }

    for(j = 0; j < length; j++){
        Stream::buffer[l+j] = buffer[j];
    }

    Stream::length.value += length;
}
//------------------------------------------------------------------------------

void Stream::add_line(const char* line){
    int j, l;
    unsigned char* temp;

    for(l = 0; line[l]; l++);
    l += 1; // Linefeed

    if(length.value + l > buffer_size){
        while(length.value + l > buffer_size) buffer_size <<= 1;
        temp = new unsigned char[buffer_size];
        for(j = 0; j < length.value; j++){
            temp[j] = buffer[j];
        }
        delete[] buffer;
        buffer = temp;
    }

    l -= 1;
    for(j = 0; j < l; j++){
        buffer[(int)length.value+j] = line[j];
    }
    buffer[(int)length.value+j] = '\n';

    length.value += l+1;
}
//------------------------------------------------------------------------------

void Stream::add_line_front(const char* line){
    int j, l;
    unsigned char* temp;

    for(l = 0; line[l]; l++);
    l += 1; // Linefeed

    if(length.value + l > buffer_size){
        while(length.value + l > buffer_size) buffer_size <<= 1;
        temp = new unsigned char[buffer_size];
        for(j = 0; j < length.value; j++){
            temp[j] = buffer[j];
        }
        delete[] buffer;
        buffer = temp;
    }

    for(j = length.value-1; j >= 0; j--){
        buffer[j+l] = buffer[j];
    }
    l -= 1;
    for(j = 0; j < l; j++){
        buffer[j] = line[j];
    }
    buffer[j] = '\n';

    length.value += l+1;
}
//------------------------------------------------------------------------------

int Stream::get_body_length(){
    int r = 0;

    Number n;
    n = reference;
    r += n.get_length();

    r += 7; // " 0 obj\n"
    r += dictionary.get_length();
    r += 8; // "\nstream\n"
    r += length.value;
    if(buffer[(int)length.value-1] != '\n') r += 1;
    r += 9; // "endstream"
    r += 8; // "\nendobj\n"

    return r;
}
//------------------------------------------------------------------------------

int Stream::get_body(char* buffer){
    int j;
    int i = 0;

    Number n;
    n = reference;
    i += n.get_output(buffer);

    buffer[i++] = ' ';
    buffer[i++] = '0';
    buffer[i++] = ' ';
    buffer[i++] = 'o';
    buffer[i++] = 'b';
    buffer[i++] = 'j';
    buffer[i++] = ' ';

    i += dictionary.get_output(buffer + i);

    buffer[i++] = '\n';
    buffer[i++] = 's';
    buffer[i++] = 't';
    buffer[i++] = 'r';
    buffer[i++] = 'e';
    buffer[i++] = 'a';
    buffer[i++] = 'm';
    buffer[i++] = '\n';

    for(j = 0; j < length.value; j++){
        buffer[i++] = Stream::buffer[j];
    }
    if(Stream::buffer[j-1] != '\n'){
        buffer[i++] = '\n';
    }

    buffer[i++] = 'e';
    buffer[i++] = 'n';
    buffer[i++] = 'd';
    buffer[i++] = 's';
    buffer[i++] = 't';
    buffer[i++] = 'r';
    buffer[i++] = 'e';
    buffer[i++] = 'a';
    buffer[i++] = 'm';

    buffer[i++] = '\n';
    buffer[i++] = 'e';
    buffer[i++] = 'n';
    buffer[i++] = 'd';
    buffer[i++] = 'o';
    buffer[i++] = 'b';
    buffer[i++] = 'j';
    buffer[i++] = '\n';

    return i;
}
//------------------------------------------------------------------------------

int Stream::get_size(){
    return length.value;
}
//------------------------------------------------------------------------------
