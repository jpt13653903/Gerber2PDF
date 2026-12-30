/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "gerber/Parser.h"
using namespace gerber;
//------------------------------------------------------------------------------

#include "toolbox/FancyPrint.h"

#include <vector>
using std::vector;
//------------------------------------------------------------------------------

Parser::Parser(
    bool enable_deprication_warnings,
    const uint8_t* buffer
):
    source::Parser("Gerber", buffer),
    processor(enable_deprication_warnings)
{
    this->enable_deprication_warnings = enable_deprication_warnings;
}
//------------------------------------------------------------------------------

Parser::~Parser()
{
}
//------------------------------------------------------------------------------

static constexpr int param(const char* name)
{
    return (name[0] << 8) | name [1];
}
//------------------------------------------------------------------------------

bool Parser::ignore_block()
{
    std::string s;

    white_space();

    if(reader.starts_with("#@!")){
        reader.advance(3);
        white_space();
        int parameter = (reader.get() << 8)
                      |  reader.get();

        switch(parameter){
            case param("TF"): return file_attribute   ();
            case param("TA"): return aperture_atribute();
            case param("TO"): return object_attribute ();
            case param("TD"): return delete_attribute ();

            default: reader.advance(-2);
        }
    }
    while(!reader.at_end() && reader.get() != '*')
        white_space();
    return true;
}
//------------------------------------------------------------------------------

void Parser::ignore_parameter()
{
    while(!reader.at_end() && reader.get() != '%')
        white_space();
}
//------------------------------------------------------------------------------

bool Parser::end_parameter(){
    if(reader.get() != '*'){
        reader.report_error("Expecting *");
        return false;
    }
    // The "%" is optional due to comment attributes
    if(reader.peek() == '%') reader.advance();

    return true;
}
//------------------------------------------------------------------------------

bool Parser::input_code()
{
    static bool has_warned = !enable_deprication_warnings;
    if(!has_warned) reader.report_warning("IC (Input Code) is deprecated");
    has_warned = true;

    if(!reader.starts_with("AS")){
        reader.report_error("Unknown encoding.  Only ASCII is supported");
        return false;
    }
    ignore_parameter();

    return true;
}
//------------------------------------------------------------------------------

bool Parser::axis_select()
{
    static bool has_warned = !enable_deprication_warnings;
    if(!has_warned) reader.report_warning("AS (Axis Select) is deprecated");
    has_warned = true;

    if(!reader.starts_with("AXBY")){
        reader.report_error("Unsupported axis assignment.  Only AXBY is supported");
        return false;
    }
    ignore_parameter();

    return true;
}
//------------------------------------------------------------------------------

bool Parser::format_specification()
{
    white_space();

    int x_integer = 0;
    int x_decimal = 0;
    int y_integer = 0;
    int y_decimal = 0;

    while(!reader.at_end()){
        switch(reader.get()){
            case 'L': processor.omit_leading_zeros (); break;
            case 'T': processor.omit_trailing_zeros(); break;

            case 'A': processor.use_absolute   (); break;
            case 'I': processor.use_incremental(); break;

            case 'N':
            case 'G':
            case 'D':
            case 'M': reader.advance(); break;

            case 'X':
                x_integer = reader.get() - '0';
                x_decimal = reader.get() - '0';
                break;

            case 'Y':
                y_integer = reader.get() - '0';
                y_decimal = reader.get() - '0';
                break;

            case '*':
                if(
                    x_integer <= 0 || x_integer > 9 ||
                    x_decimal <= 0 || x_decimal > 9 ||
                    y_integer <= 0 || y_integer > 9 ||
                    y_decimal <= 0 || y_decimal > 9
                ){
                    reader.report_error("Invalid format specification");
                    return false;
                }
                processor.set_format(x_integer, x_decimal, y_integer, y_decimal);
                break;

            case '%':
                return true;

            default:
                reader.report_error("Invalid format specification");
                return false;
        }
    }
    reader.report_error("Invalid format specification");
    return false;
}
//------------------------------------------------------------------------------

bool Parser::mirror_image()
{
    static bool has_warned = !enable_deprication_warnings;
    if(!has_warned) reader.report_warning("MI (Mirror Image) is deprecated");
    has_warned = true;

    reader.report_warning("MI (Mirror Image) not implemented");
    ignore_parameter();
    return true;
}
//------------------------------------------------------------------------------

bool Parser::mode_of_units()
{
    if(reader.starts_with("IN"))
        processor.use_inches();

    else if(reader.starts_with("MM"))
        processor.use_mm();

    else{
        reader.report_error("Invalid mode of units");
        return false;
    }
    reader.advance(2);
    if(!reader.starts_with("*%")){
        reader.report_error("Expecting *%");
        return false;
    }
    reader.advance(2);
    return true;
}
//------------------------------------------------------------------------------

bool Parser::offset()
{
    static bool has_warned = !enable_deprication_warnings;
    if(!has_warned) reader.report_warning("OF (Offset) is deprecated");
    has_warned = true;

    double a_offset = 0.0;
    double b_offset = 0.0;

    while(!reader.at_end()){
        switch(reader.get()){
            case 'A':
                if(!decimal(a_offset)){
                    reader.report_error("Invalid A offset");
                    return false;
                }
                break;

            case 'B':
                if(!decimal(b_offset)){
                    reader.report_error("Invalid B offset");
                    return false;
                }
                break;

            case '*':
                if(a_offset != 0.0 || b_offset != 0.0)
                    reader.report_warning("Ignoring offset");
                break;

            case '%':
                return true;

            default:
                reader.report_error("Invalid offset parameter");
                return false;
        }
    }
    reader.report_error("Invalid offset parameter");
    return false;
}
//------------------------------------------------------------------------------

bool Parser::scale_factor()
{
    static bool has_warned = !enable_deprication_warnings;
    if(!has_warned) reader.report_warning("SF (Scale Factor) is deprecated");
    has_warned = true;

    double a_scale = 1.0;
    double b_scale = 1.0;

    while(!reader.at_end()){
        switch(reader.get()){
            case 'A':
                if(!decimal(a_scale)){
                    reader.report_error("Invalid A scaling factor");
                    return false;
                }
                break;

            case 'B':
                if(!decimal(b_scale)){
                    reader.report_error("Invalid B scaling factor");
                    return false;
                }
                break;

            case '*':
                if(a_scale != 1.0 || b_scale != 1.0)
                    reader.report_warning("Ignoring scaling factor");
                break;

            case '%':
                return true;

            default:
                reader.report_error("Invalid scaling factor");
                return false;
        }
    }
    reader.report_error("Invalid scaling factor");
    return false;
}
//------------------------------------------------------------------------------

bool Parser::image_justify()
{
    static bool has_warned = !enable_deprication_warnings;
    if(!has_warned) reader.report_warning("IJ (Image Justify) is deprecated");
    has_warned = true;

    bool a_left = true;
    bool b_left = true;

    while(!reader.at_end()){
        switch(reader.get()){
            case 'A':
                if(reader.peek() == 'L')
                    a_left = true;

                else if(reader.peek() == 'C')
                    a_left = false;

                else{
                    reader.report_error("Invalid A justification");
                    return false;
                }
                break;

            case 'B':
                if(reader.peek() == 'L')
                    b_left = true;

                else if(reader.peek() == 'C')
                    b_left = false;

                else{
                    reader.report_error("Invalid B justification");
                    return false;
                }
                break;

            case '*':
                if(!a_left || !b_left)
                    reader.report_warning("Ignoring image justification");
                break;

            case '%':
                return true;

            default:
                reader.report_error("Invalid image justification");
                return false;
        }
    }
    reader.report_error("Invalid image justification");
    return false;
}
//------------------------------------------------------------------------------

bool Parser::image_name()
{
    static bool has_warned = !enable_deprication_warnings;
    if(!has_warned) reader.report_warning("IN (Image Name) is deprecated");
    has_warned = true;

    std::string value;
    if(!name(value)) return false;

    return end_parameter();
}
//------------------------------------------------------------------------------

bool Parser::image_offset()
{
    static bool has_warned = !enable_deprication_warnings;
    if(!has_warned) reader.report_warning("IO (Image Offset) is deprecated");
    has_warned = true;

    double a_offset = 0.0;
    double b_offset = 0.0;

    while(!reader.at_end()){
        switch(reader.get()){
            case 'A':
                if(!decimal(a_offset)){
                    reader.report_error("Invalid A offset");
                    return false;
                }
                break;

            case 'B':
                if(!decimal(b_offset)){
                    reader.report_error("Invalid B offset");
                    return false;
                }
                break;

            case '*':
                if(a_offset != 0.0 || b_offset != 0.0)
                    reader.report_warning("Ignoring image offset");
                break;

            case '%':
                return true;

            default:
                reader.report_error("Invalid image offset");
                return false;
        }
    }
    reader.report_error("Invalid image offset");
    return false;
}
//------------------------------------------------------------------------------

bool Parser::image_polarity()
{
    static bool has_warned = !enable_deprication_warnings;
    if(!has_warned) reader.report_warning("IP (Image Polarity) is deprecated");
    has_warned = true;

    if(reader.starts_with("POS")){
        /* Ignore the default */
    }
    else if(reader.starts_with("NEG")){
        reader.report_warning("Ignoring image polarity");
    }
    else{
        reader.report_error("Invalid mode of units");
        return false;
    }
    reader.advance(3);

    if(!reader.starts_with("*%")){
        reader.report_error("Expecting *%");
        return false;
    }
    reader.advance(2);
    return true;
}
//------------------------------------------------------------------------------

bool Parser::image_rotation()
{
    static bool has_warned = !enable_deprication_warnings;
    if(!has_warned) reader.report_warning("IR (Image Rotation) is deprecated");
    has_warned = true;

    int angle = 0;
    if(!integer(angle)){
        reader.report_error("Invalid image rotation");
        return false;
    }
    if(angle != 0)
        reader.report_warning("Ignoring image rotation");

    if(!reader.starts_with("*%")){
        reader.report_error("Expecting *%");
        return false;
    }
    reader.advance(2);
    return true;
}
//------------------------------------------------------------------------------

bool Parser::plot_film()
{
    static bool has_warned = !enable_deprication_warnings;
    if(!has_warned) reader.report_warning("PF (Plot film) is deprecated");
    has_warned = true;

    std::string film;
    if(!name(film)) return false;

    return end_parameter();
}
//------------------------------------------------------------------------------

bool Parser::aperture_definition()
{
    // TODO
    ignore_parameter();

    return true;
}
//------------------------------------------------------------------------------

bool Parser::aperture_macro()
{
    // TODO
    ignore_parameter();

    return true;
}
//------------------------------------------------------------------------------

bool Parser::knockout()
{
    static bool has_warned = !enable_deprication_warnings;
    if(!has_warned) reader.report_warning("KO (Knockout) is deprecated");
    has_warned = true;

    bool has_parameters = false;

    if(reader.peek() == 'C' || reader.peek() == 'D'){
        has_parameters = true;
        reader.advance();
    }
    if(reader.peek() == 'X'){
        has_parameters = true;
        int64_t value;
        int digits;
        reader.advance();
        if(!integer(value, digits)){
            reader.report_error("Invalid knockout box");
            return false;
        }
        if(reader.get() != 'Y'){
            reader.report_error("Invalid knockout box");
            return false;
        }
        if(!integer(value, digits)){
            reader.report_error("Invalid knockout box");
            return false;
        }
        if(reader.get() != 'I'){
            reader.report_error("Invalid knockout box");
            return false;
        }
        if(!integer(value, digits)){
            reader.report_error("Invalid knockout box");
            return false;
        }
        if(reader.get() != 'J'){
            reader.report_error("Invalid knockout box");
            return false;
        }
        if(!integer(value, digits)){
            reader.report_error("Invalid knockout box");
            return false;
        }
    }
    else if(reader.peek() == 'K'){
        has_parameters = true;
        reader.advance();
        double value;
        if(!decimal(value)){
            reader.report_error("Invalid knockout box");
            return false;
        }
    }

    if(has_parameters)
        reader.report_warning("Ignoring knockout");

    return end_parameter();
}
//------------------------------------------------------------------------------

bool Parser::level_name()
{
    static bool has_warned = !enable_deprication_warnings;
    if(!has_warned) reader.report_warning("LN (Level Name) is deprecated");
    has_warned = true;

    std::string value;
    if(!string(value)) return false;

    return end_parameter();
}
//------------------------------------------------------------------------------

bool Parser::level_polarity()
{
    switch(reader.get()){
        case 'D': processor.set_dark (); break;
        case 'C': processor.set_clear(); break;
        default:
            reader.report_error("Invalid level polarity");
            return false;
    }
    return end_parameter();
}
//------------------------------------------------------------------------------

bool Parser::load_mirroring()
{
    if(reader.starts_with("XY")){
        reader.advance(2);
        processor.load_mirroring(true, true);
    }
    else switch(reader.get()){
        case 'N': processor.load_mirroring(false, false); break;
        case 'X': processor.load_mirroring(true,  false); break;
        case 'Y': processor.load_mirroring(false, true ); break;
        default:
            reader.report_error("Invalid mirroring parameter");
            return false;
    }
    return end_parameter();
}
//------------------------------------------------------------------------------

bool Parser::load_rotation()
{
    double angle;
    if(!decimal(angle)){
        reader.report_error("Invalid rotation parameter");
        return false;
    }
    processor.load_rotation(angle);

    return end_parameter();
}
//------------------------------------------------------------------------------

bool Parser::load_scaling()
{
    double factor;
    if(!decimal(factor)){
        reader.report_error("Invalid scaling parameter");
        return false;
    }
    processor.load_scaling(factor);

    return end_parameter();
}
//------------------------------------------------------------------------------

bool Parser::aperture_block()
{
    switch(reader.peek()){
        case 'D':{
            reader.advance();
            int index;
            if(!integer(index) || index < 10){
                reader.report_error("Invalid aperture block index");
                return false;
            }
            processor.begin_aperture_block(index);
            break;
        }
        case '*':
            processor.end_aperture_block();
            break;

        default:
            reader.report_error("Invalid aperture block parameter");
            return false;
    }
    return end_parameter();
}
//------------------------------------------------------------------------------

bool Parser::step_and_repeat()
{

    if(reader.peek() == 'X'){
        int    x_repeats;
        int    y_repeats;
        double x_distance;
        double y_distance;

        reader.advance();

        if(!integer(x_repeats) || x_repeats <= 1){
            reader.report_error("Invalid step-and-repeat X repeats");
            return false;
        }
        if(reader.get() != 'Y'){
            reader.report_error("Invalid step-and-repeat parameter");
            return false;
        }
        if(!integer(y_repeats) || y_repeats <= 1){
            reader.report_error("Invalid step-and-repeat Y repeats");
            return false;
        }
        if(reader.get() != 'I'){
            reader.report_error("Invalid step-and-repeat parameter");
            return false;
        }
        if(!decimal(x_distance) || x_distance < 0.0){
            reader.report_error("Invalid step-and-repeat X distance");
            return false;
        }
        if(reader.get() != 'J'){
            reader.report_error("Invalid step-and-repeat parameter");
            return false;
        }
        if(!decimal(y_distance) || y_distance < 0.0){
            reader.report_error("Invalid step-and-repeat Y distance");
            return false;
        }
        if(x_repeats == 1 && y_repeats == 1)
            processor.end_step_and_repeat();
        else
            processor.begin_step_and_repeat(x_repeats,  y_repeats,
                                            x_distance, y_distance);
    }
    else if(reader.peek() == '*'){
        processor.end_step_and_repeat();
    }
    return end_parameter();
}
//------------------------------------------------------------------------------

bool Parser::include_file()
{
    static bool has_warned = !enable_deprication_warnings;
    if(!has_warned) reader.report_warning("IF (Include File) is deprecated");
    has_warned = true;

    std::string filename;
    if(!string(filename)) return false;

    reader.report_warning("Ignoring include file command");

    return end_parameter();
}
//------------------------------------------------------------------------------

bool Parser::attribute(Processor::Attribute& attribute)
{
    if(!name(attribute.name)){
        reader.report_error("Invalid attribute name");
        return false;
    }

    while(reader.peek() == ','){
        reader.advance();
        std::string s;
        if(!field(s)){
            reader.report_error("Invalid attribute field");
            return false;
        }
        attribute.fields.push_back(std::move(s));
    }
    return end_parameter();
}
//------------------------------------------------------------------------------

bool Parser::file_attribute()
{
    Processor::Attribute a;
    if(!attribute(a)) return false;

    processor.file_attribute(a);
    return true;
}
//------------------------------------------------------------------------------

bool Parser::aperture_atribute()
{
    Processor::Attribute a;
    if(!attribute(a)) return false;

    processor.aperture_attribute(a);
    return true;
}
//------------------------------------------------------------------------------

bool Parser::object_attribute()
{
    Processor::Attribute a;
    if(!attribute(a)) return false;

    processor.object_attribute(a);
    return true;
}
//------------------------------------------------------------------------------

bool Parser::delete_attribute()
{
    std::string attribute_name;
    if(!name(attribute_name)){
        reader.report_error("Invalid attribute name");
        return false;
    }
    processor.delete_attribute(attribute_name);

    return end_parameter();
}
//------------------------------------------------------------------------------

bool Parser::parameter()
{
    reader.advance();

    white_space();

    if(reader.peek() == '%'){
        reader.advance();
        return true;
    }
    if(reader.peek(1) == '%'){
        reader.advance(2);
        return true;
    }

    int parameter = (reader.get() << 8)
                  |  reader.get();

    switch(parameter){
        case param("IC"): return input_code();

        case param("AS"): return axis_select();
        case param("FS"): return format_specification();
        case param("MI"): return mirror_image();
        case param("MO"): return mode_of_units();
        case param("OF"): return offset();
        case param("SF"): return scale_factor();

        case param("IJ"): return image_justify();
        case param("IN"): return image_name();
        case param("IO"): return image_offset();
        case param("IP"): return image_polarity();
        case param("IR"): return image_rotation();
        case param("PF"): return plot_film();

        case param("AD"): return aperture_definition();
        case param("AM"): return aperture_macro();

        case param("KO"): return knockout();
        case param("LN"): return level_name();
        case param("LP"): return level_polarity();

        case param("LM"): return load_mirroring();
        case param("LR"): return load_rotation();
        case param("LS"): return load_scaling();

        case param("AB"): return aperture_block();
        case param("SR"): return step_and_repeat();

        case param("IF"): return include_file();

        case param("TF"): return file_attribute();
        case param("TA"): return aperture_atribute();
        case param("TO"): return object_attribute();
        case param("TD"): return delete_attribute();

        default:;
    }

    char s[0x100];
    snprintf(s, 0x100, "Unrecognised parameter %c%c", parameter >> 8, parameter & 0xFF);
    reader.report_warning(s);
    ignore_parameter();

    return true;
}
//------------------------------------------------------------------------------

bool Parser::n_code()
{
    reader.advance();
    int code;
    return integer(code);
}
//------------------------------------------------------------------------------

bool Parser::g_code()
{
    reader.advance();
    int code;
    if(!integer(code)) return false;

    switch(code){
        case  4: if(!ignore_block()) return false; break;

        case 70: processor.use_inches(); break;
        case 71: processor.use_mm    (); break;

        case 90: processor.use_absolute   (); break;
        case 91: processor.use_incremental(); break;

        case  1: processor.use_linear     (); break;
        case 10: processor.use_linear10X  (); break;
        case 11: processor.use_linear0_1X (); break;
        case 12: processor.use_linear0_01X(); break;

        case  2: processor.use_clockwise_circular        (); break;
        case  3: processor.use_counter_clockwise_circular(); break;
        case 74: processor.use_single_quadrant           (); break;
        case 75: processor.use_multi_quadrant            (); break;

        case 36: processor.begin_region(); break;
        case 37: processor.end_region  (); break;

        case  0: processor.prepare_move (); break;
        case 54: processor.prepare_tool (); break;
        case 55: processor.prepare_flash(); break;

        default:{
            char s[0x100];
            snprintf(s, 0x100, "Unknown G-Code %2d", code);
            reader.report_error(s);
            return false;
        }
    }
    return true;
}
//------------------------------------------------------------------------------

bool Parser::d_code()
{
    reader.advance();
    int code;
    if(!integer(code)) return false;

    switch(code){
        case 1: processor.plot (); break;
        case 2: processor.move (); break;
        case 3: processor.flash(); break;

        default:
            if(code < 10){
                char s[0x100];
                snprintf(s, 0x100, "Unknown D-Code %2d", code);
                reader.report_error(s);
                return false;
            }
            processor.select_aperture(code);
    }
    return true;
}
//------------------------------------------------------------------------------

bool Parser::m_code()
{
    static bool has_warned = !enable_deprication_warnings;

    reader.advance();
    int code;
    if(!integer(code)) return false;

    switch(code){
        case 0: // Program stop
            if(!has_warned) reader.report_warning("Deprecated stop command M00");
            has_warned = true;
            return true;

        case 1: // Optional stop
            if(!has_warned) reader.report_warning("Deprecated stop command M01");
            has_warned = true;
            return true;

        case 2:
            return true;

        default:{
            char s[0x100];
            snprintf(s, 0x100, "Unknown M-Code %2d", code);
            reader.report_error(s);
            return false;
        }
    }
}
//------------------------------------------------------------------------------

bool Parser::coordinate()
{
    char axis = reader.get();
    int64_t value  = 0;
    int     digits = 0;

    if(!integer(value, digits)) return false;

    switch(axis){
        case 'X': processor.next_x(value, digits); break;
        case 'Y': processor.next_y(value, digits); break;
        case 'I': processor.next_i(value, digits); break;
        case 'J': processor.next_j(value, digits); break;
        default: break;
    }
    return true;
}
//------------------------------------------------------------------------------

bool Parser::start()
{
    while(!reader.at_end()){
        white_space();

        switch(reader.peek()){
            case '%': if(!parameter()) return false; break;
            case 'N': if(!n_code   ()) return false; break;
            case 'G': if(!g_code   ()) return false; break;
            case 'D': if(!d_code   ()) return false; break;
            case 'M': return m_code();

            case 'X':
            case 'Y':
            case 'I':
            case 'J': if(!coordinate()) return false; break;

            case '*':
                reader.advance();
                processor.end_of_word();
                break;

            default:
                reader.report_error("Unknown word");
                return false;
        }
    }
    return true;
}
//------------------------------------------------------------------------------

