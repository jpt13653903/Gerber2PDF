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

#include "pdf/Indirect.h"
using namespace pdf;
//------------------------------------------------------------------------------

#include "pdf/Number.h"
//------------------------------------------------------------------------------

Indirect::Indirect(){
    reference = 0;
    object    = 0;
}
//------------------------------------------------------------------------------

int Indirect::get_length(){
    int r = 0;

    Number n;
    n = reference;
    r += n.get_length();
    r += 4; // The generation number, spaces and "R"

    return r;
}
//------------------------------------------------------------------------------

int Indirect::get_output(char* buffer){
    int i = 0;

    Number n;
    n = reference;
    i += n.get_output(buffer);

    buffer[i++] = ' ';
    buffer[i++] = '0';
    buffer[i++] = ' ';
    buffer[i++] = 'R';

    return i;
}
//------------------------------------------------------------------------------

int Indirect::get_body_length(){
    int r = 0;

    Number n;
    n = reference;
    r += n.get_length();
    r += 7; // The generation number, "obj" and newline and spaces
    if(object) r += object->get_length();
    r += 8; // Newline and the "endobj" keyword

    return r;
}
//------------------------------------------------------------------------------

int Indirect::get_body(char* buffer){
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

    if(object) i += object->get_output(buffer + i);

    buffer[i++] = ' ';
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
