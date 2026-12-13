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

#include "afm/Parser.h"
using namespace afm;
//------------------------------------------------------------------------------

#include "toolbox/FancyPrint.h"
//------------------------------------------------------------------------------

Parser::Parser(){
    buffer = 0;
    index  = 0;
    length = 0;
}
//------------------------------------------------------------------------------

Parser::~Parser(){
    if(buffer) delete[] buffer;
}
//------------------------------------------------------------------------------

bool Parser::open(const char* file_name){
    bool b;

    if(file.open(file_name, toolbox::FileWrapper::Access::Read)){
        index  = 0;
        length = file.get_size();
        buffer = new char[length];
        b = (file.read(buffer, length) == length);
        file.close();
        return b;

    }else{
        error("%s", toolbox::get_error_string(GetLastError()));
    }

    return false;
}
//------------------------------------------------------------------------------

void Parser::close(){
    if(buffer) delete[] buffer;
    buffer = 0;
    index  = 0;
    length = 0;
}
//------------------------------------------------------------------------------

int Parser::compare(const char* s1, const char* s2){
    int j;

    for(j = 0; s1[j] && s2[j]; j++){
        if(s1[j] < s2[j]) return -1;
        if(s1[j] > s2[j]) return  1;
    }

    if(s1[j]) return  1;
    if(s2[j]) return -1;

    return 0;
}
//------------------------------------------------------------------------------

bool Parser::get_end_of_line(){
    get_white_space();

    if(index < length && buffer[index] == '\n'){
        index++;
        return true;
    }

    if(index < length-1 && buffer[index] == '\r' && buffer[index+1] == '\n'){
        index += 2;
        return true;
    }

    return false;
}
//------------------------------------------------------------------------------

void Parser::get_white_space(){
    while(index < length){
        if(
            buffer[index] != ' ' &&
            buffer[index] != '\t'
        ) return;
        index++;
    }
}
//------------------------------------------------------------------------------

char* Parser::get_line(){
    unsigned j    = 0;
    unsigned f    = index;
    char*    line = 0;

    while(f < length && buffer[f] != '\r' && buffer[f] != '\n') f++;

    line = new char[f - index + 1];
    while(index < f){
        line[j++] = buffer[index++];
    }
    line[j] = 0;

    get_end_of_line();

    return line;
}
//------------------------------------------------------------------------------

bool Parser::find_end(char* key){
    int  j;
    char string[0x100];

    key[0] = 'E';
    key[1] = 'n';
    key[2] = 'd';

    for(j = 5; key[j]; j++){
        key[j-2] = key[j];
    }
    key[j-2] = 0;

    while(get_key(string)){
        if(!compare(string, key)){
            get_end_of_line();
            return true;
        }
        while(index < length && buffer[index] != '\n') index++;
        index++;
    }

    return false;
}
//------------------------------------------------------------------------------

bool Parser::get_key(char* key){
    int      j = 0;
    unsigned i = index;

    while(get_end_of_line());

    while(index < length){
        switch(buffer[index]){
            case ' ':
            case '\t':
            case '\r':
            case '\n':
                key[j] = 0;
                return (j > 0);

            default:
                break;
        }
        key[j++] = buffer[index];
        index++;
    }

    index = i;
    return false;
}
//------------------------------------------------------------------------------

bool Parser::get_string(char* string){
    int      j = 0;
    unsigned i = index;

    get_white_space();

    while(index < length){
        switch(buffer[index]){
            case '\r':
            case '\n':
                string[j] = 0;
                return (j > 0);

            default:
                break;
        }
        string[j++] = buffer[index];
        index++;
    }

    index = i;
    return false;
}
//------------------------------------------------------------------------------

bool Parser::get_name(char* name){
    int      j = 0;
    unsigned i = index;

    get_white_space();

    while(index < length){
        switch(buffer[index]){
            case ' ':
            case '\t':
            case '\r':
            case '\n':
                name[j] = 0;
                return (j > 0);

            default:
                break;
        }
        name[j++] = buffer[index];
        index++;
    }

    index = i;
    return false;
}
//------------------------------------------------------------------------------

bool Parser::get_number(double* number){
    bool     negative = false;
    double   integer  = 0.0;
    double   fraction = 0.0;
    double   scale    = 0.1;
    unsigned i        = index;

    get_white_space();

    if(index < length && buffer[index] == '-'){
        index++;
        negative = true;
    }else if(index < length && buffer[index] == '+'){
        index++;
    }

    while(index < length){
        if(buffer[index] == '.'){
            index++;
            while(index < length){
                if(buffer[index] < '0' || buffer[index] > '9'){
                    if(index == i+1){
                        index = i;
                        return false;
                    }
                    *number = integer + fraction;
                    if(negative) *number *= -1.0;
                    return true;
                }
                fraction += (buffer[index] - '0') * scale;
                scale    /= 10.0;
                index++;
            }
        }

        if(buffer[index] < '0' || buffer[index] > '9'){
            if(index == i) return false;
            *number = integer;
            if(negative) *number *= -1.0;
            return true;
        }
        integer *= 10.0;
        integer += (buffer[index] - '0');
        index++;
    }

    index = i;
    return false;
}
//------------------------------------------------------------------------------

bool Parser::get_hex_integer(unsigned* integer){
    unsigned t = 0;
    unsigned i = index;

    get_white_space();

    if(index > length) return false;
    if(buffer[index] != '<') return false;
    index++;

    while(index < length){
        if(buffer[index] >= '0' && buffer[index] <= '9'){
            t *= 0x10;
            t += (buffer[index] - '0');
            index++;

        }else if(buffer[index] >= 'a' && buffer[index] <= 'f'){
            t *= 0x10;
            t += (buffer[index] - 'a' + 10);
            index++;

        }else if(buffer[index] >= 'A' && buffer[index] <= 'F'){
            t *= 0x10;
            t += (buffer[index] - 'A' + 10);
            index++;

        }else{
            if(index == i) return false;
            if(buffer[index] != '>'){
                index = i;
                return false;
            }
            index++;
            *integer = t;
            return true;
        }
    }

    index = i;
    return false;
}
//------------------------------------------------------------------------------

bool Parser::get_integer(int* integer){
    bool     negative = false;
    int      t        = 0;
    unsigned i        = index;

    get_white_space();

    if(index < length && buffer[index] == '-'){
        index++;
        negative = true;
    }else if(index < length && buffer[index] == '+'){
        index++;
    }

    if(buffer[index] == '<'){
        unsigned u;
        if(!get_hex_integer(&u)) return false;
        *integer = u;
        return true;
    }

    while(index < length){
        if(buffer[index] < '0' || buffer[index] > '9'){
            if(index == i) return false;
            *integer = t;
            if(negative) *integer *= -1.0;
            return true;
        }
        t *= 10;
        t += (buffer[index] - '0');
        index++;
    }

    index = i;
    return false;
}
//------------------------------------------------------------------------------

bool Parser::get_boolean(bool* boolean){
    unsigned i = index;

    get_white_space();

    if(index < length-3       &&
       buffer[index  ] == 't' &&
       buffer[index+1] == 'r' &&
       buffer[index+2] == 'u' &&
       buffer[index+3] == 'e' ){
        *boolean = true;
        return true;
    }

    if(index < length-4       &&
       buffer[index  ] == 'f' &&
       buffer[index+1] == 'a' &&
       buffer[index+2] == 'l' &&
       buffer[index+3] == 's' &&
       buffer[index+4] == 'e' ){
        *boolean = false;
        return true;
    }

    index = i;
    return false;
}
//------------------------------------------------------------------------------

bool Parser::ignore(char* key){
    char c;

    c = key[5];
    key[5] = 0;
    if(!compare(key, "Start")){
        key[5] = c;
        if(!find_end(key)) return false;
    }else{
        while(index < length && buffer[index] != '\n') index++;
        index++;
    }

    return true;
}
//------------------------------------------------------------------------------

bool Parser::ignore_char_section(){
    while(index < length){
        if(buffer[index] == ';'){
            index++;
            break;

        }else if(buffer[index] == '\n'){
            break;
        }
        index++;
    }

    if(index < length) return true;

    return false;
}
//------------------------------------------------------------------------------
