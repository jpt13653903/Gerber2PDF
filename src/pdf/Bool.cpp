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

#include "pdf/Bool.h"
using namespace pdf;
//------------------------------------------------------------------------------

int Bool::get_length(){
    if(value) return 4;
    return 5;
}
//------------------------------------------------------------------------------

int Bool::get_output(char* buffer){
    if(value){
        buffer[0] = 't';
        buffer[1] = 'r';
        buffer[2] = 'u';
        buffer[3] = 'e';
        return 4;
    }else{
        buffer[0] = 'f';
        buffer[1] = 'a';
        buffer[2] = 'l';
        buffer[3] = 's';
        buffer[4] = 'e';
        return 5;
    }
}
//------------------------------------------------------------------------------

