/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#define DEBUG

#include "drill/Parser.h"
using namespace drill;
//------------------------------------------------------------------------------

#include <string_view>

#include "toolbox/FancyPrint.h"

using std::string_view;
//------------------------------------------------------------------------------

Parser::Parser(const uint8_t* buffer): source::Parser("Drill", buffer)
{
}
//------------------------------------------------------------------------------

Parser::~Parser()
{
}
//------------------------------------------------------------------------------

bool Parser::define_format()
{
    if(reader.starts_with("LZ")){
        reader.advance(2);
        processor.omit_trailing_zeros();
    }
    else if(reader.starts_with("TZ")){
        reader.advance(2);
        processor.omit_leading_zeros();
    }
    if(reader.peek() == ',')
        reader.advance();

    if(reader.peek() == '0'){
        int int_digits = 0;
        while(reader.peek() == '0'){
            int_digits++;
            reader.advance();
        }

        if(reader.peek() != '.'){
            reader.report_error("Invalid format specifier");
            return false;
        }
        reader.advance();

        int fraction_digits = 0;
        while(reader.peek() == '0'){
            fraction_digits++;
            reader.advance();
        }
        processor.set_format(int_digits, fraction_digits);
    }
    return true;
}
//------------------------------------------------------------------------------

bool Parser::define_drill_width()
{
    int index;
    if(!integer(index)){
        reader.report_error("Invalid tool definition");
        return false;
    }
    while(!reader.at_end()){
        switch(reader.peek()){
            case 'C':{
                reader.advance();
                double diameter;
                if(!decimal(diameter)){
                    reader.report_error("Invalid tool diameter");
                    return false;
                }
                return processor.define_tool(index, diameter);
            }
            case '\n':
            case '\r':
                reader.report_error("Tool definition without size");
                return false;
        }
    }
    reader.report_error("Tool definition without size");
    return false;
}
//------------------------------------------------------------------------------

bool Parser::comment_file_format()
{
    if(reader.peek() == '='){
        reader.advance();
        if(reader.is_digit()){
            int int_digits = reader.get() - '0';
            if(reader.peek() == ':'){
                reader.advance();
                if(reader.is_digit()){
                    int fraction_digits = reader.get() - '0';
                    processor.set_format(int_digits, fraction_digits);
                }
            }
        }
    }
    return true;
}
//------------------------------------------------------------------------------

bool Parser::comment_hole_size()
{
    while(reader.peek() == ' ') reader.advance();

    int index;
    if(!integer(index)) return false;

    while(reader.peek() == '.' || reader.peek() == ' ') reader.advance();
    while(reader.peek() == '=' || reader.peek() == ' ') reader.advance();

    double diameter;
    if(!decimal(diameter)) return false;

    while(!reader.at_end() && !reader.is_newline()){
        if(reader.starts_with("PLATED")){
            reader.advance(6);
            while(reader.peek() == ' ') reader.advance();

            if(reader.starts_with("MM")){
                if(!processor.format_valid()){
                    reader.report_warning("Hole size specified in header comments,\n"
                                 "         but the coordinate format is not yet specified.\n"
                                 "         Assuming metric 5.5");
                    processor.use_mm();
                    processor.set_format(5, 5);
                }
                return processor.define_tool(index, diameter);
            }
            else if(reader.starts_with("MILS")){
                if(!processor.format_valid()){
                    reader.report_warning("Hole size specified in header comments,\n"
                                 "         but the coordinate format is not yet specified.\n"
                                 "         Assuming inch 2.4");
                    processor.use_inches();
                    processor.set_format(2, 4);
                }
                return processor.define_tool(index, diameter/1000);
            }
            reader.report_warning("Comment-style tool definition without unit-of-measure");
            return true;
        }
        reader.advance();
    }
    return false;
}
//------------------------------------------------------------------------------

bool Parser::parse_comment()
{
    while(reader.peek() == ' ') reader.advance();

    if(reader.starts_with("FILE_FORMAT")){
        reader.advance(11);
        comment_file_format();
    }
    else if(reader.starts_with("Holesize")){
        reader.advance(8);
        comment_hole_size();
    }
    return true;
}
//------------------------------------------------------------------------------

bool Parser::header()
{
    while(!reader.at_end()){
        switch(reader.get()){
            case 'I':
                if(reader.starts_with("NCH")){
                    reader.advance(3);
                    processor.use_inches();

                    if(reader.peek() == ','){
                        reader.advance();
                        define_format();
                    }
                }
                break;

            case 'M':
                if(reader.starts_with("ETRIC")){
                    reader.advance(5);
                    processor.use_mm();

                    if(reader.peek() == ','){
                        reader.advance();
                        define_format();
                    }
                }
                else if(reader.starts_with("95")){
                    reader.get_line();
                    return true;
                }
                break;

            case 'T':
                if(!define_drill_width()) return false;
                break;

            case '%':
                reader.get_line();
                return true;

            case ';':
                parse_comment();
                break;

            default:
                break;
        }
        reader.advance(-1);
        reader.get_line();
    }
    reader.report_error("Unexpected end of file");
    return false;
}
//------------------------------------------------------------------------------

bool Parser::coordinate()
{
    while(!reader.at_end()){
        if(reader.is_newline()){
            processor.end_of_word();
            return true;
        }
        char axis = reader.get();

        int64_t value  = 0;
        int     digits = 0;
        if(!integer(value, digits)) return false;

        switch(axis){
            case 'X': processor.next_x(value, digits); break;
            case 'Y': processor.next_y(value, digits); break;
            case 'I': processor.next_i(value, digits); break;
            case 'J': processor.next_j(value, digits); break;
            case 'A': processor.next_a(value, digits); break;

            case 'G':
                if(value == 85){
                    processor.drill_slot();
                    break;
                }
                else{
                    reader.report_error("Invalid embedded G-code");
                    return false;
                }

            default: break;
        }
    }
    processor.end_of_word();
    return true;
}
//------------------------------------------------------------------------------

bool Parser::repeat_hole()
{
    int repeats;
    if(!integer(repeats)) return false;

    while(!reader.at_end()){
        if(reader.is_newline()){
            processor.repeat_hole(repeats);
            reader.advance(-1);
            return true;
        }
        char axis = reader.get();

        int64_t value  = 0;
        int     digits = 0;
        if(!integer(value, digits)) return false;

        switch(axis){
            case 'X': processor.next_x(value, digits); break;
            case 'Y': processor.next_y(value, digits); break;
            default: break;
        }
    }
    processor.repeat_hole(repeats);
    return true;
}
//------------------------------------------------------------------------------

bool Parser::m_code(bool& end_of_file)
{
    int code;
    if(!integer(code)) return false;

    switch(code){
        case 48:
            reader.report_error("Unexpected start-of-header");
            return false;

        case 30:
            end_of_file = true;
            return true;

        case 15:
            processor.set_routing();
            break;

        case 16:
        case 17:
            processor.set_retracted();
            break;

        case 0:
            if(!processor.select_next_tool()){
                reader.report_error("Cannot select tool");
                return false;
            }
            break;

        default:
            return true;
    }
    return true;
}
//------------------------------------------------------------------------------

bool Parser::g_code()
{
    int code;
    if(!integer(code)) return false;

    switch(code){
        case 5:
        case 81:
            processor.use_drill();
            processor.set_retracted();
            break;

        case 0:
        case 1:
            processor.use_route_linear();
            coordinate();
            break;

        case 2:
            processor.use_clockwise_circular();
            coordinate();
            break;

        case 3:
            processor.use_counter_clockwise_circular();
            coordinate();
            break;

        case 32:
            processor.use_clockwise_canned();
            coordinate();
            break;

        case 33:
            processor.use_counter_clockwise_canned();
            coordinate();
            break;

        case 90:
            processor.use_absolute();
            break;

        case 91:
            processor.use_incremental();
            break;

        case 93:
            reader.report_warning("Zero-set command (G93) ignored");
            break;

        default:
            reader.report_error("Unknown G-Code");
            return false;
    }
    return true;
}
//------------------------------------------------------------------------------

bool Parser::body()
{
    while(!reader.at_end()){
        switch(reader.get()){
            case 'T':{
                int index;
                if(!integer(index)){
                    reader.report_error("Invalid tool selection");
                    return false;
                }
                if(!processor.select_tool(index)){
                    reader.report_error("Cannot select tool");
                    return false;
                }
                break;
            }

            case 'X':
            case 'Y':
            case 'I':
            case 'J':
            case 'A':
                reader.advance(-1);
                coordinate();
                break;

            case 'R':
                repeat_hole();
                break;

            case 'M':{
                bool end_of_file = false;
                if(!m_code(end_of_file)) return false;
                if(end_of_file) return true;
                break;
            }

            case 'G':
                if(!g_code()) return false;
                break;

            default:
                break;
        }
        reader.advance(-1);
        reader.get_line();
    }
    return true;
}
//------------------------------------------------------------------------------

bool Parser::start()
{
    if(!header()) return false;
    if(!processor.format_valid()){
        error("Undefined drill coordinate format");
        return false;
    }
    if(!body()) return false;
    return true;
}
//------------------------------------------------------------------------------

