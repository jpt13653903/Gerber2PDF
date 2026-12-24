/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "drill/Processor.h"
using namespace drill;
//------------------------------------------------------------------------------

#include <math.h>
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

bool Processor::format_valid()
{
    return (format.int_digits      != 0)
        && (format.fraction_digits != 0)
        && (unit != Unit::Unknown);
}
//------------------------------------------------------------------------------

void Processor::define_tool(int index, double diameter)
{
    // TODO
}
//------------------------------------------------------------------------------

void Processor::select_tool(int index)
{
    // TODO
}
//------------------------------------------------------------------------------

void select_next_tool()
{
    // TODO
}
//------------------------------------------------------------------------------

void Processor::set_routing  (){ z_axis = Z_Axis::Routing;   }
void Processor::set_retracted(){ z_axis = Z_Axis::Retracted; }
//------------------------------------------------------------------------------

void Processor::use_drill                     () { mode = Mode::Drill;            }
void Processor::use_route_move                () { mode = Mode::Route_Move;       }
void Processor::use_route_linear              () { mode = Mode::Route_Linear;     }
void Processor::use_clockwise_circular        () { mode = Mode::Route_CW;         }
void Processor::use_counter_clockwise_circular() { mode = Mode::Route_CCW;        }
void Processor::use_clockwise_canned          () { mode = Mode::Route_Canned_CW;  }
void Processor::use_counter_clockwise_canned  () { mode = Mode::Route_Canned_CCW; }
//------------------------------------------------------------------------------

double Processor::get_coordinate(int64_t value, int digits)
{
    double result = value;

    int shift = -format.fraction_digits;
    if(format.omit_trailing_zeros){
        shift += format.int_digits + format.fraction_digits - digits;
    }
    result *= pow(10, shift);

    if(unit == Unit::Inches) return result * 25.4;
    return result;
}
//------------------------------------------------------------------------------

void Processor::next_x(int64_t value, int digits)
{
    next_point.x = get_coordinate(value, digits);
}
//------------------------------------------------------------------------------

void Processor::next_y(int64_t value, int digits)
{
    next_point.y = get_coordinate(value, digits);
}
//------------------------------------------------------------------------------

void Processor::next_i(int64_t value, int digits)
{
    next_offset.x = get_coordinate(value, digits);
}
//------------------------------------------------------------------------------

void Processor::next_j(int64_t value, int digits)
{
    next_offset.y = get_coordinate(value, digits);
}
//------------------------------------------------------------------------------

void Processor::next_a(int64_t value, int digits)
{
    next_offset.x = get_coordinate(value, digits);
    next_offset.y = 0;
}
//------------------------------------------------------------------------------

void Processor::drill_slot()
{
    // TODO G85 code
    if(pX != X) fprintf(Output, "X%d", X);
    if(pY != Y) fprintf(Output, "Y%d", Y);
    fprintf(Output, "D02*\n");
    pX = X;
    pY = Y;

    Z_Axis = Z_Routing;
    Mode   = Mode_Route_Linear;
    DoCoord(Index+3);
    Z_Axis = Z_Retracted;
    Mode   = Mode_Drill;
}
//------------------------------------------------------------------------------

void Processor::end_of_word()
{
    switch(mode){
        case Mode::Drill:
            if(pX != X) fprintf(Output, "X%d", X);
            if(pY != Y) fprintf(Output, "Y%d", Y);
            fprintf(Output, "D03*\n");
            break;

        case Mode::Route_Canned_CW:
        case Mode::Route_Canned_CCW:
            fprintf(Output, "X%dY%dD02*\n", X+R, Y);
            fprintf(Output, "I%dJ0D01*\n" ,  -R   );
            fprintf(Output, "X%dY%dD02*\n", X  , Y);
            break;

        default:
            if(Z_Axis == Z_Routing){
                switch(Mode){
                    case Mode::Route_Move:
                    case Mode::Route_Linear:
                        if(pX != X) fprintf(Output, "X%d", X);
                        if(pY != Y) fprintf(Output, "Y%d", Y);
                        fprintf(Output, "D01*\n");
                        break;

                    case Mode::Route_CW:
                        DoArc(pX, pY, X, Y, R, false);
                        break;

                    case Mode::Route_CCW:
                        DoArc(pX, pY, X, Y, R, true);
                        break;

                    default:
                        break;
                }
            }else{ // Move only
                if(pX != X) fprintf(Output, "X%d", X);
                if(pY != Y) fprintf(Output, "Y%d", Y);
                fprintf(Output, "D02*\n");
            }
            break;
    }
    current = next_point;
}
//------------------------------------------------------------------------------

void Processor::repeat_hole(int repeats)
{
    // TODO: Use next.x and next.y to run a repeated hole pattern
    int X = pX, Y = pY;
    for(int n = 0; n < Count; n++){
        X += dX;
        Y += dY;
        if(pX != X) fprintf(Output, "X%d", X);
        if(pY != Y) fprintf(Output, "Y%d", Y);
        fprintf(Output, "D03*\n");
        pX = X;
        pY = Y;
    }
}
//------------------------------------------------------------------------------

