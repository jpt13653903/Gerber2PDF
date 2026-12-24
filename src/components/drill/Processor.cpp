/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "drill/Processor.h"
using namespace drill;
//------------------------------------------------------------------------------

Processor::Processor()
{
}
//------------------------------------------------------------------------------

Processor::~Processor()
{
}
//------------------------------------------------------------------------------

    if(!recognised_format){
        error("Unrecognised drill coordinate format");
        return false;
    }
//------------------------------------------------------------------------------

void Processor::use_inches()
{
    if(!format.int_digits)      format.int_digits      = 2;
    if(!format.fraction_digits) format.fraction_digits = 4;
}
//------------------------------------------------------------------------------

void Processor::use_mm()
{
    if(!format.int_digits)      format.int_digits      = 3;
    if(!format.fraction_digits) format.fraction_digits = 3;
}
//------------------------------------------------------------------------------

void Processor::omit_leading_zeros () { format.omit_trailing_zeros = false; }
void Processor::omit_trailing_zeros() { format.omit_trailing_zeros = true;  }
//------------------------------------------------------------------------------

void Processor::set_format(int int_digits, int fraction_digits)
{
    format.int_digits      = int_digits;
    format.fraction_digits = fraction_digits;
}
//------------------------------------------------------------------------------

void Processor::define_tool(int index, double diameter)
{
    // TODO
}
//------------------------------------------------------------------------------

