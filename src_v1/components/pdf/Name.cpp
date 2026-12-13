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

#include "pdf/Name.h"
using namespace pdf;
//------------------------------------------------------------------------------

Name::Name(){
    value = 0;
}
//------------------------------------------------------------------------------

Name::~Name(){
    if(value){
        delete[] value;
    }
}
//------------------------------------------------------------------------------

void Name::set(const char* value){
    int j, q;

    unsigned char* val = (unsigned char*)value;

    for(j = 0; value[j]; j++){
        if(
            val[j]  < '!'  || // 0x21
            val[j]  > '~'  || // 0x7E
            val[j] == '('  ||
            val[j] == ')'  ||
            val[j] == '<'  ||
            val[j] == '>'  ||
            val[j] == '['  ||
            val[j] == ']'  ||
            val[j] == '{'  ||
            val[j] == '}'  ||
            val[j] == '/'  ||
            val[j] == '%'  ||
            val[j] == '#'
        ) j += 2;
    }

    if(Name::value) delete[] Name::value;
    Name::value = new unsigned char[j+1];

    j = 0;
    q = 0;
    while(val[j]){
        if(
            val[j]  < '!'  || // 0x21
            val[j]  > '~'  || // 0x7E
            val[j] == '('  ||
            val[j] == ')'  ||
            val[j] == '<'  ||
            val[j] == '>'  ||
            val[j] == '['  ||
            val[j] == ']'  ||
            val[j] == '{'  ||
            val[j] == '}'  ||
            val[j] == '/'  ||
            val[j] == '%'  ||
            val[j] == '#'
        ){
            Name::value[q] = '#';
            q++;
            Name::value[q] = (val[j] >> 4) + '0';
            if(Name::value[q] > '9') Name::value[q] += 'A' - '0' - 10;
            q++;
            Name::value[q] = (val[j] & 0x0F) + '0';
            if(Name::value[q] > '9') Name::value[q] += 'A' - '0' - 10;

        }else{
            Name::value[q] = val[j];
        }
        q++;
        j++;
    }
    Name::value[q] = 0;
}
//------------------------------------------------------------------------------

char* Name::get(){
    return (char*)value;
}
//------------------------------------------------------------------------------

bool Name::empty(){
    if(!value   ) return true;
    if( value[0]) return false;
    return true;
}
//------------------------------------------------------------------------------

bool Name::equal(const char* string){
    if(!value ) return false;
    if(!string) return false;

    int j;

    for(j = 0; string[j] && value[j]; j++){
        if(string[j] != value[j]) return false;
    }
    if(string[j] != value[j]) return false;

    return true;
}
//------------------------------------------------------------------------------

bool Name::equivalent(const char* string){
    if(!value ) return false;
    if(!string) return false;

    Name sanitised;
    sanitised.set(string);
    return equal(sanitised.get());
}
//------------------------------------------------------------------------------

int Name::get_length(){
    if(!value) return 0;

    int r = 0;
    while(value[r]) r++;
    return r+1;
}
//------------------------------------------------------------------------------

int Name::get_output(char* buffer){
    if(!value) return 0;

    int i = 0;

    buffer[0] = '/';
    while(value[i]){
        buffer[i+1] = value[i];
        i++;
    }

    return i+1;
}
//------------------------------------------------------------------------------

