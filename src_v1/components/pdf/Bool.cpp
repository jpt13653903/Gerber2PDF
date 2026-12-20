/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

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
    }
    else{
        buffer[0] = 'f';
        buffer[1] = 'a';
        buffer[2] = 'l';
        buffer[3] = 's';
        buffer[4] = 'e';
        return 5;
    }
}
//------------------------------------------------------------------------------

