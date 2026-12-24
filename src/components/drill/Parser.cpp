/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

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
            int_digits++;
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
                double diameter;
                if(!decimal(diameter)){
                    reader.report_error("Invalid tool diameter");
                    return false;
                }
                processor.define_tool(index, diameter);
                return true;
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

    while(reader.peek() == '.' ||
          reader.peek() == '=' ||
          reader.peek() == ' ') reader.advance();

    double diameter;
    if(!decimal(diameter)) return false;

    while(!reader.at_end() && reader.peek() != '\r' && reader.peek() != '\n'){
        if(reader.starts_with("PLATED")){
            reader.advance(6);
            while(reader.peek() == ' ') reader.advance();

            if(reader.starts_with("MM")){
                warning("Hole size specified in header, but the coordinate format is not yet specified.  Assuming metric 5.5");
                processor.use_mm();
                processor.set_format(5, 5);
                processor.define_tool(index, diameter);
            }
            else if(reader.starts_with("MILS")){
                warning("Hole size specified in header, but the coordinate format is not yet specified.  Assuming inch 2.4");
                processor.use_inches();
                processor.set_format(2, 4);
                processor.define_tool(index, diameter);
            }
            return true;
        }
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

bool Parser::body()
{
    while(!reader.at_end())
        convert_line(reader.read_line());

    else{
        switch(line[0]){
            case 'T':
                tool = get_tool(&char_count);
                if(tool > 0 && tool <= max_tool) fprintf(Output, "D%02d*\n", tool+10);
                tool_selected = true;
                break;

            case 'X':
            case 'Y':
            case 'I':
            case 'J':
            case 'A':
                do_coord(0);
                break;

            case 'R':
                do_repeat();
                break;

            case 'M':
                if     (IsLine("M48")) Header = true;
                else if(IsLine("M30")) fprintf(Output, "M02*\n");
                else if(IsLine("M15")) z_axis = Z_Axis::Routing;
                else if(IsLine("M16")) z_axis = Z_Axis::Retracted;
                else if(IsLine("M17")) z_axis = Z_Axis::Retracted;
                else if(IsLine("M00")){
                    tool++;
                    if(tool > 0 && tool <= max_tool) fprintf(Output, "D%02d*\n", tool+10);
                    tool_selected = true;
                }
                break;

            case 'G':
                if(
                    (line[1] == '0' && line[2] == '5') |
                    (line[1] == '8' && line[2] == '1')
                ){
                    z_axis = Z_Axis::Retracted;
                    mode   = Mode::Drill;
                    fprintf(Output, "G01*\n");

                }else if(line[1] == '0' && line[2] == '0'){
                    mode = Mode::Route_Move;
                    do_coord(3);

                }else if(line[1] == '0' && line[2] == '1'){
                    mode = Mode::Route_Linear;
                    fprintf(Output, "G01*\n");
                    do_coord(3);

                }else if(line[1] == '0' && line[2] == '2'){
                    mode = Mode::Route_CW;
                    fprintf(Output, "G02*\nG75*\n");
                    do_coord(3);

                }else if(line[1] == '0' && line[2] == '3'){
                    mode = Mode::Route_CCW;
                    fprintf(Output, "G03*\nG75*\n");
                    do_coord(3);

                }else if(line[1] == '3' && line[2] == '2'){
                    mode = Mode::Route_Canned_CW;
                    fprintf(Output, "G02*\nG75*\n");
                    do_coord(3);

                }else if(line[1] == '3' && line[2] == '3'){
                    mode = Mode::Route_Canned_CCW;
                    fprintf(Output, "G03*\nG75*\n");
                    do_coord(3);

                }else if(line[1] == '9' && line[2] == '0'){
                }else if(line[1] == '9' && line[2] == '3'){
                    printf("Warning: Zero-set command (G93) ignored\n");

                }else{
                    printf(
                        "Warning: Unsupported code: G%c%c\\n"
                        "\n%s",
                        line[1], line[2],
                        bug_report_string
                    );
                }

            default:
                break;
        }
    }
    return true;
}
//------------------------------------------------------------------------------

bool Parser::start()
{
    if(!header()) return false;
    if(!body()) return false;
    return true;
}
//------------------------------------------------------------------------------

