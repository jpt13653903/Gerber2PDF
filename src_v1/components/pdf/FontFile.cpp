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

#include "pdf/FontFile.h"
using namespace pdf;
//------------------------------------------------------------------------------

#include "toolbox/FileWrapper.h"
#include "toolbox/FancyPrint.h"
//------------------------------------------------------------------------------

FontFile::FontFile(){
    update();
}
//------------------------------------------------------------------------------

void FontFile::update(){
    dictionary.clear();
    dictionary.add_entry("Length" , &length );

    if(!filter.empty()) dictionary.add_entry("Filter", &filter);

    dictionary.add_entry("Length1", &length1);
    dictionary.add_entry("Length2", &length2);
    dictionary.add_entry("Length3", &length3);
}
//------------------------------------------------------------------------------

bool FontFile::starts(const char* s1, const char* s2){
    int j;
    for(j = 0; s2[j]; j++){
        if(s1[j] != s2[j]) return false;
    }
    return true;
}
//------------------------------------------------------------------------------

void FontFile::calculate_lengths(char* buffer, int length){
    // Length1: length in bytes of the clear-text portion
    // Length2: length in bytes of the encrypted portion
    // Length3: length in bytes of the fixed-content portion

    int j = 0;
    while(j < length-17){
        if(starts(buffer+j, "currentfile eexec")) break;
        j++;
    }
    j += 17;
    if(buffer[j] == '\r') j++;
    if(buffer[j] == '\n') j++;

    length1 = j;

    while(j < length-10){
        if(starts(buffer+j, "0000000000")) break;
        j++;
    }

    length2 = j - length1.value;
    length3 = length - j;
}
//------------------------------------------------------------------------------

bool FontFile::load_pfb(const char* file_name){
    int   length;
    char* buffer;
    toolbox::FileWrapper file;

    if(file.open(file_name, toolbox::FileWrapper::Access::Read)){
        length = file.get_size();
        buffer = new char[length];
        file.read(buffer, length);
        add_binary((unsigned char*)buffer, length);
        file.close();
        calculate_lengths(buffer, length);
        delete[] buffer;
        return true;

    }else{
        error("%s", toolbox::get_error_string(GetLastError()));
    }

    return false;
}
//------------------------------------------------------------------------------
