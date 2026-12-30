/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#define DEBUG

#include "drill/Processor.h"
using namespace drill;
//------------------------------------------------------------------------------

#include <math.h>

#include "toolbox/FancyPrint.h"
//------------------------------------------------------------------------------

Processor::Processor()
{
}
//------------------------------------------------------------------------------

Processor::~Processor()
{
}
//------------------------------------------------------------------------------

void Processor::use_inches()
{
    unit = Unit::Inches;
    if(!format.int_digits)      format.int_digits      = 2;
    if(!format.fraction_digits) format.fraction_digits = 4;
}
//------------------------------------------------------------------------------

void Processor::use_mm()
{
    unit = Unit::Millimetres;
    if(!format.int_digits)      format.int_digits      = 3;
    if(!format.fraction_digits) format.fraction_digits = 3;
}
//------------------------------------------------------------------------------

void Processor::omit_leading_zeros () { format.omit_trailing_zeros = false; }
void Processor::omit_trailing_zeros() { format.omit_trailing_zeros = true;  }
//------------------------------------------------------------------------------

void Processor::use_absolute   () { format.absolute = true;  }
void Processor::use_incremental() { format.absolute = false; }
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

bool Processor::define_tool(int index, double diameter)
{
    switch(unit){
        case Unit::Millimetres: break;
        case Unit::Inches:      diameter *= 25.4; break;
        default:
            error("Defining tool before defining unit-of-measure");
            return false;
    }
    if(tools.contains(index) && fabs(tools[index] - diameter) > 1e-9)
        warning("Redefining tool %d", index);

    tools[index] = diameter;
    if(tool < 0) tool = index;

    return true;
}
//------------------------------------------------------------------------------

bool Processor::select_tool(int index)
{
    if(!tools.contains(index)){
        error("Invalid tool index %d", index);
        return false;
    }
    tool = index;
    return true;
}
//------------------------------------------------------------------------------

bool Processor::select_next_tool()
{
    return select_tool(tool+1);
}
//------------------------------------------------------------------------------

void Processor::set_routing  (){ z_axis = Z_Axis::Routing;   }
void Processor::set_retracted(){ z_axis = Z_Axis::Retracted; }
//------------------------------------------------------------------------------

void Processor::use_drill                     () { mode = Mode::Drill;                       }
void Processor::use_route_linear              () { mode = Mode::RouteLinear;                 }
void Processor::use_clockwise_circular        () { mode = Mode::RouteClockwise;              }
void Processor::use_counter_clockwise_circular() { mode = Mode::RouteCounterClockwise;       }
void Processor::use_clockwise_canned          () { mode = Mode::RouteCannedClockwise;        }
void Processor::use_counter_clockwise_canned  () { mode = Mode::RouteCannedCounterClockwise; }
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
    if(!format.absolute) next_point.x += current.x;
}
//------------------------------------------------------------------------------

void Processor::next_y(int64_t value, int digits)
{
    next_point.y = get_coordinate(value, digits);
    if(!format.absolute) next_point.y += current.y;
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
    // if(pX != X) fprintf(Output, "X%d", X);
    // if(pY != Y) fprintf(Output, "Y%d", Y);
    // fprintf(Output, "D02*\n");
    // pX = X;
    // pY = Y;
    //
    // Z_Axis = Z_Routing;
    // Mode   = Mode_Route_Linear;
    // DoCoord(Index+3);
    // Z_Axis = Z_Retracted;
    // Mode   = Mode_Drill;
}
//------------------------------------------------------------------------------

void Processor::end_of_word()
{
    // switch(mode){
    //     case Mode::Drill:
    //         if(pX != X) fprintf(Output, "X%d", X);
    //         if(pY != Y) fprintf(Output, "Y%d", Y);
    //         fprintf(Output, "D03*\n");
    //         break;
    //
    //     case Mode::RouteCannedClockwise:
    //     case Mode::RouteCannedCounterClockwise:
    //         fprintf(Output, "X%dY%dD02*\n", X+R, Y);
    //         fprintf(Output, "I%dJ0D01*\n" ,  -R   );
    //         fprintf(Output, "X%dY%dD02*\n", X  , Y);
    //         break;
    //
    //     default:
    //         if(Z_Axis == Z_Routing){
    //             switch(Mode){
    //                 case Mode::RouteLinear:
    //                     if(pX != X) fprintf(Output, "X%d", X);
    //                     if(pY != Y) fprintf(Output, "Y%d", Y);
    //                     fprintf(Output, "D01*\n");
    //                     break;
    //
    //                 case Mode::RouteClockwise:
    //                     DoArc(pX, pY, X, Y, R, false);
    //                     break;
    //
    //                 case Mode::RouteCounterClockwise:
    //                     DoArc(pX, pY, X, Y, R, true);
    //                     break;
    //
    //                 default:
    //                     break;
    //             }
    //         }else{ // Move only
    //             if(pX != X) fprintf(Output, "X%d", X);
    //             if(pY != Y) fprintf(Output, "Y%d", Y);
    //             fprintf(Output, "D02*\n");
    //         }
    //         break;
    // }
    current = next_point;
}
//------------------------------------------------------------------------------

void Processor::repeat_hole(int repeats)
{
    // TODO: Use next.x and next.y to run a repeated hole pattern
    // int X = pX, Y = pY;
    // for(int n = 0; n < Count; n++){
    //     X += dX;
    //     Y += dY;
    //     if(pX != X) fprintf(Output, "X%d", X);
    //     if(pY != Y) fprintf(Output, "Y%d", Y);
    //     fprintf(Output, "D03*\n");
    //     pX = X;
    //     pY = Y;
    // }
}
//------------------------------------------------------------------------------

