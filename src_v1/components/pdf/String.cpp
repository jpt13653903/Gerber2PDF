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

#include "pdf/String.h"
using namespace pdf;
//------------------------------------------------------------------------------

#include "toolbox/Unicode.h"
//------------------------------------------------------------------------------

using namespace std;
//------------------------------------------------------------------------------

String::String(){
}
//------------------------------------------------------------------------------

String::~String(){
}
//------------------------------------------------------------------------------

void String::set(const char* string){
    int j;
    for(j = 0; string[j]; j++);
    set(string, j);
}
//------------------------------------------------------------------------------

void String::set(const char* string, unsigned length){
    unsigned n;
    uint8_t  c;

    value.clear();

    for(n = 0; n < length; n++){
        c = string[n];
        switch(c){
            case '(' : value.append("\\("     ); break;
            case ')' : value.append("\\)"     ); break;
            case '\\': value.append("\\\\"    ); break;
            case '\n': value.append("\\n"     ); break;
            case '\r': value.append("\\r"     ); break;
            case '\t': value.append("\\t"     ); break;
            case '\b': value.append("\\b"     ); break;
            case '\f': value.append("\\f"     ); break;
            default  : value.append(1, (char)c); break;
        }
    }
}
//------------------------------------------------------------------------------

void String::set(
    int year,
    int month,
    int day,
    int hour,
    int minute,
    int second
){
    char s[0x100];

    if(month > 0){
        if(day > 0){
            sprintf(s, "D:%04d%02d%02d%02d%02d%02d",
                       year, month, day, hour, minute, second);
        }else{
            sprintf(s, "D:%04d%02d", year, month);
        }
    }else{
        sprintf(s, "D:%04d", year);
    }

    value.assign(s);
}
//------------------------------------------------------------------------------

void String::set_unicode(const char* string){
    bool has_unicode = false;

    u16string utf16 = toolbox::unicode::to_utf16(string);

    std::string utf16_be;

    utf16_be.append(1, (char)((uint8_t)254));
    utf16_be.append(1, (char)((uint8_t)255));

    for(int n = 0; utf16[n]; n++){
        if(utf16[n] >= 0x80) has_unicode = true;
        utf16_be.append(1, (char)((uint8_t)(utf16[n] >> 8   )));
        utf16_be.append(1, (char)((uint8_t)(utf16[n] &  0xFF)));
    }

    if(has_unicode) set(utf16_be.c_str(), utf16_be.length());
    else            set(string);
}
//------------------------------------------------------------------------------

bool String::empty(){
    return value.empty();
}
//------------------------------------------------------------------------------


int String::get_length(){
    return value.length() + 2;
}
//------------------------------------------------------------------------------

int String::get_output(char* buffer){
    unsigned n;

    buffer[0] = '(';
    for(n = 0; n < value.length(); n++) buffer[n+1] = value[n];
    buffer[n+1] = ')';

    return n+2;
}
//------------------------------------------------------------------------------

