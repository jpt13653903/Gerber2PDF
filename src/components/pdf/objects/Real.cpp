/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "pdf/objects/Real.h"
using namespace pdf::objects;
//------------------------------------------------------------------------------

#include <math.h>

#include "toolbox/FancyPrint.h"

using std::string;
//------------------------------------------------------------------------------

Real::Real()
{
    may_compress = true;
}
//------------------------------------------------------------------------------

Real::Real(double value)
{
    may_compress = true;
    this->value = value;
}
//------------------------------------------------------------------------------

string Real::stringify() const
{
    if(!isfinite(value)){
        warning("Converting non-finite number to 0");
        return "0";
    }
    if(value == 0) return "0";

    double value = this->value;

    string result;
    if(value < 0){
        result += '-';
        value  *= -1;
    }

    int shift = 0;
    while(value > 1e8){
        value /= 10;
        shift -= 1;
    }
    while(value < 1e8){
        value *= 10;
        shift += 1;
    }

    uint64_t u = round(value);
    while(u % 10 == 0){
        u /= 10;
        shift -= 1;
    }
    string reversed;
    while(u){
        reversed += (u % 10) + '0';
        u /= 10;
    }

    int digits = reversed.length();
    if(shift >= digits){
        reversed.append(shift-digits+1, '0');
        digits = reversed.length();
    }
    for(int n = digits-1; n >= 0; n--){
        if(n == shift-1) result += '.';
        result += reversed[n];
    }
    while(shift < 0){
        result += '0';
        shift++;
    }
    return result;
}
//------------------------------------------------------------------------------

