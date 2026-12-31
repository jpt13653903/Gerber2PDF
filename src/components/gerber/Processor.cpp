/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "gerber/Processor.h"
using namespace gerber;
//------------------------------------------------------------------------------

#include <math.h>

#include "toolbox/FancyPrint.h"

using std::string_view;
//------------------------------------------------------------------------------

Processor::Processor(bool enable_deprication_warnings, source::Image* image)
{
    this->enable_deprication_warnings = enable_deprication_warnings;
    this->image = image;
}
//------------------------------------------------------------------------------

Processor::~Processor()
{
}
//------------------------------------------------------------------------------

void Processor::use_mm    () { unit = Unit::Millimetres; }
void Processor::use_inches() { unit = Unit::Inches; }
//------------------------------------------------------------------------------

void Processor::omit_leading_zeros () { format.omit_trailing_zeros = false; }
void Processor::omit_trailing_zeros() { format.omit_trailing_zeros = true; }
void Processor::use_absolute       () { format.absolute = true; }
void Processor::use_incremental    () { format.absolute = false; }
//------------------------------------------------------------------------------

void Processor::set_format(int x_integer, int x_decimal, int y_integer, int y_decimal)
{
    format.x_integer = x_integer;
    format.x_decimal = x_decimal;
    format.y_integer = y_integer;
    format.y_decimal = y_decimal;
}
//------------------------------------------------------------------------------

void Processor::set_image_name(const std::string& name)
{
    image->name = name;
    image->name.erase(image->name.find_last_not_of(" \t\n\r\f\v") + 1);
}
//------------------------------------------------------------------------------

void Processor::set_level_name(const std::string& name)
{
    // Image name (or the first level name) takes priority
    if(image->name.empty()){
        image->name = name;
        image->name.erase(image->name.find_last_not_of(" \t\n\r\f\v") + 1);
    }
}
//------------------------------------------------------------------------------

void Processor::use_linear()
{
    plot_mode = PlotMode::Linear;
}
//------------------------------------------------------------------------------

void Processor::use_linear10X()
{
    static bool has_warned = !enable_deprication_warnings;
    if(!has_warned) warning("G10 (Linear 10x Scale) is deprecated");
    has_warned = true;

    plot_mode = PlotMode::Linear10X;
}
//------------------------------------------------------------------------------

void Processor::use_linear0_1X()
{
    static bool has_warned = !enable_deprication_warnings;
    if(!has_warned) warning("G11 (Linear 0.1x Scale) is deprecated");
    has_warned = true;

    plot_mode = PlotMode::Linear0_1X;
}
//------------------------------------------------------------------------------

void Processor::use_linear0_01X()
{
    static bool has_warned = !enable_deprication_warnings;
    if(!has_warned) warning("G12 (Linear 0.01x Scale) is deprecated");
    has_warned = true;

    plot_mode = PlotMode::Linear0_01X;
}
//------------------------------------------------------------------------------

void Processor::use_clockwise_circular()
{
    plot_mode = PlotMode::ClockwiseCircular;
}
//------------------------------------------------------------------------------

void Processor::use_counter_clockwise_circular()
{
    plot_mode = PlotMode::CounterClockwiseCircular;
}
//------------------------------------------------------------------------------

void Processor::use_single_quadrant()
{
    static bool has_warned = !enable_deprication_warnings;
    if(!has_warned) warning("G74 (Single quadrant) is deprecated");
    has_warned = true;

    arc_mode = ArcMode::SingleQuadrant;
}
//------------------------------------------------------------------------------

void Processor::use_multi_quadrant()
{
    arc_mode = ArcMode::MultiQuadrant;
}
//------------------------------------------------------------------------------

void Processor::set_dark (){ polarity = Polarity::Dark; }
void Processor::set_clear(){ polarity = Polarity::Clear; }
//------------------------------------------------------------------------------

void Processor::load_mirroring(bool X, bool Y)
{
    // TODO
}
//------------------------------------------------------------------------------

void Processor::load_rotation(double angle)
{
    // TODO
}
//------------------------------------------------------------------------------

void Processor::load_scaling(double factor)
{
    // TODO
}
//------------------------------------------------------------------------------

void Processor::begin_region()
{
    // TODO
    has_run_command = true;
}
//------------------------------------------------------------------------------

void Processor::end_region()
{
    // TODO
    has_run_command = true;
}
//------------------------------------------------------------------------------

void Processor::begin_aperture_block(int index)
{
    // TODO
}
//------------------------------------------------------------------------------

void Processor::end_aperture_block()
{
    // TODO
}
//------------------------------------------------------------------------------

void Processor::begin_step_and_repeat(
    int    x_repeats,  int    y_repeats,
    double x_distance, double y_distance
){
    // TODO
}
//------------------------------------------------------------------------------

void Processor::end_step_and_repeat()
{
    // TODO
}
//------------------------------------------------------------------------------

void Processor::file_attribute(const Attribute& attribute)
{
    // TODO
}
//------------------------------------------------------------------------------

void Processor::aperture_attribute(const Attribute& attribute)
{
    // TODO
}
//------------------------------------------------------------------------------

void Processor::object_attribute(const Attribute& attribute)
{
    // TODO
}
//------------------------------------------------------------------------------

void Processor::delete_attribute(const std::string& name)
{
    // TODO
}
//------------------------------------------------------------------------------

void Processor::prepare_move()
{
    static bool has_warned = !enable_deprication_warnings;
    if(!has_warned) warning("G00 (Move) is deprecated");
    has_warned = true;

    exposure = false;
}
//------------------------------------------------------------------------------

void Processor::prepare_tool()
{
    static bool has_warned = !enable_deprication_warnings;
    if(!has_warned) warning("G54 (Prepare Tool) is deprecated");
    has_warned = true;

    exposure = false;
}
//------------------------------------------------------------------------------

void Processor::prepare_flash()
{
    static bool has_warned = !enable_deprication_warnings;
    if(!has_warned) warning("G55 (Prepare Flash) is deprecated");
    has_warned = true;

    exposure = false;
}
//------------------------------------------------------------------------------

void Processor::plot()
{
    exposure = true;
    // TODO
    current = next_point;
    has_run_command = true;
}
//------------------------------------------------------------------------------

void Processor::move()
{
    exposure = false;
    // TODO
    current = next_point;
    has_run_command = true;
}
//------------------------------------------------------------------------------

void Processor::flash()
{
    // TODO
    current = next_point;
    exposure = false;
    has_run_command = true;
}
//------------------------------------------------------------------------------

void Processor::select_aperture(int code)
{
    // TODO
    exposure = false;
    has_run_command = true;
}
//------------------------------------------------------------------------------

double Processor::get_coordinate(int64_t value, int digits, int integer, int decimal)
{
    double result = value;

    int shift = -decimal;
    if(format.omit_trailing_zeros){
        shift += integer + decimal - digits;
    }
    switch(plot_mode){
        case PlotMode::Linear10X:   shift += 1; break;
        case PlotMode::Linear0_1X:  shift -= 1; break;
        case PlotMode::Linear0_01X: shift -= 2; break;
        default:;
    }
    result *= pow(10, shift);

    if(unit == Unit::Inches) return result * 25.4;
    return result;
}
//------------------------------------------------------------------------------

void Processor::next_x(int64_t value, int digits)
{
    next_point.x = get_coordinate(value, digits, format.x_integer, format.x_decimal);
    if(!format.absolute) next_point.x += current.x;
}
void Processor::next_y(int64_t value, int digits)
{
    next_point.y = get_coordinate(value, digits, format.y_integer, format.y_decimal);
    if(!format.absolute) next_point.y += current.y;
}
void Processor::next_i(int64_t value, int digits)
{
    next_offset.x = get_coordinate(value, digits, format.x_integer, format.x_decimal);
}
void Processor::next_j(int64_t value, int digits)
{
    next_offset.y = get_coordinate(value, digits, format.y_integer, format.y_decimal);
}
//------------------------------------------------------------------------------

void Processor::end_of_word()
{
    if(!has_run_command){
        if(exposure) plot();
        else         move();
    }
    has_run_command = false;
}
//------------------------------------------------------------------------------

