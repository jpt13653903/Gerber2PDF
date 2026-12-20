/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "pdf/Number.h"
using namespace pdf;
//------------------------------------------------------------------------------

Number::Number(){
    value = 0.0;
}
//------------------------------------------------------------------------------

double Number::operator= (double number){
    value = number;
    return number;
}
//------------------------------------------------------------------------------

static int mod10(double f){
    if(f < 10e16){
        return round(f - 10.0 * floor(f / 10.0));
    }
    else{
        return 0;
    }
}
//------------------------------------------------------------------------------

int Number::get_length(){
    int    r = 0;
    int    d;
    double scale;
    double i, f; // integer and fraction
    double val;

    if(value ==  0.0/0.0 ||
          value ==  1.0/0.0 ||
          value == -1.0/0.0 ) return 1;

    val = value;
    if(val < 0.0){
        r++;
        val *= -1.0;
    }

    i     = val;
    d     = 10;
    scale = 10e9;
    while(i > 1.0){
        scale /= 10.0;
        i     /= 10.0;
        d--;
    }

    i = floor( val);
    f = round((val - i) * scale);
    while(f >= scale){
        i++;
        f = round(f - scale);
    }

    if(i == 0.0) r++; // The leading zero
    while(i >= 1.0){
        r++;
        i = floor(i / 10.0);
    }

    integer_part = r;

    bool b = false;
    if(f > 0.0){
        r++; // The decimal point
        while(d){
            if(b || (mod10(f) > 0)){
                r++;
                b = true;
            }
            f = floor(f / 10.0);
            d--;
        }
    }

    return r;
}
//------------------------------------------------------------------------------

int Number::get_output(char* buffer){
    int    l;
    int    d;
    double scale;
    double val;
    double i,  f; // integer and fraction
    int    j;     // The index;

    if(value ==  0.0/0.0 ||
       value ==  1.0/0.0 ||
       value == -1.0/0.0 ){
        printf("Warning: Undefined number\n");
        buffer[0] = '0';
        return 1;
    }

    l  = get_length();

    val = value;
    if(val < 0){
        buffer[0] = '-';
        val      *= -1.0;
    }

    i     = val;
    d     = 10;
    scale = 10e9;
    while(i > 1.0){
        scale /= 10.0;
        i     /= 10.0;
        d--;
    }

    i = floor(val);
    f = round((val - i) * scale);
    while(f >= scale){
        i++;
        f = round(f - scale);
    }

    j = integer_part-1;
    if(i == 0.0) buffer[j] = '0';
    while(i >= 1.0){
        buffer[j] = mod10(i) + '0';
        j--;
        i = floor(i / 10.0);
    }

    bool b = false;
    j = l-1;
    if(f > 0.0){
        buffer[integer_part] = '.';
        while(d){
            if(b || (mod10(f) > 0)){
                buffer[j] = mod10(f) + '0';
                j--;
                b = true;
            }
            f = floor(f / 10.0);
            d--;
        }
    }

    return l;
}
//------------------------------------------------------------------------------

