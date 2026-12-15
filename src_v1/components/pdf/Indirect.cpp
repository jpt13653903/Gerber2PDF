/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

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
