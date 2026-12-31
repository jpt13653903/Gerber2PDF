/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "source/Parser.h"
using namespace source;
//------------------------------------------------------------------------------

#include "toolbox/Unicode.h"
using toolbox::unicode::to_utf8;
//------------------------------------------------------------------------------

Parser::Parser(const char* name, const uint8_t* buffer): reader(name, (const char*)buffer)
{
}
//------------------------------------------------------------------------------

Parser::~Parser()
{
}
//------------------------------------------------------------------------------

void Parser::white_space()
{
    while(!reader.at_end()){
        switch(reader.peek()){
            case '\r': case '\n':
                reader.new_line();
                break;

            case ' ' : case '\t': case '\f': case '\v':
                reader.advance();
                break;

            default:
                return;
        }
    }
}
//------------------------------------------------------------------------------

bool Parser::integer(int64_t& value, int& digits)
{
    bool negative = false;

    value  = 0;
    digits = 0;

    white_space();

    if(reader.peek() != '-' &&
       reader.peek() != '+' &&
      !reader.is_digit()
    ) return false;

    if(reader.peek() == '-'){
        negative = true;
        reader.advance();
    }
    else if(reader.peek() == '+'){
        reader.advance();
    }
    while(reader.is_digit()){
        value = 10*value + (reader.get() - '0');
        digits++;
    }
    if(negative) value *= -1;
    return true;
}
//------------------------------------------------------------------------------

bool Parser::integer(int& value)
{
    int64_t large = value;
    int     digits;
    bool    result = integer(large, digits);

    value = large;
    return result;
}
//------------------------------------------------------------------------------

bool Parser::decimal(double& value)
{
    uint32_t  integer  = 0;
    bool      negative = false;
    double    scale    = 0.1;

    white_space();

    if(reader.peek() != '-' &&
       reader.peek() != '+' &&
       reader.peek() != '.' &&
      !reader.is_digit()
    ) return false;

    if(reader.peek() == '-'){
        negative = true;
        reader.advance();
    }
    else if(reader.peek() == '+'){
        reader.advance();
    }
    while(reader.is_digit()){
        integer = 10*integer + (reader.get() - '0');
    }
    value = integer;

    if(reader.peek() == '.'){
        reader.advance();
        while(reader.is_digit()){
            value += (reader.get() - '0') * scale;
            scale *= 0.1;
        }
    }

    if(negative) value *= -1;
    return true;
}
//------------------------------------------------------------------------------

bool Parser::string(std::string& value, bool is_field)
{
    value.clear();

    white_space();

    while(!reader.at_end()){
        switch(reader.peek()){
            case 0:
                reader.report_error("Null in name not allowed");
                return false;

            case '*':
            case '%':
                return true;

            case ',':
                if(is_field)
                    return true;
                else
                    value += reader.get();
                break;

            case '\\':
                reader.advance();
                switch(reader.peek()){
                    case 'u':{
                        uint32_t character;
                        if(!reader.read_hex(4, character)){
                            reader.report_error("Invalid escape sequence");
                            return false;
                        }
                        value += to_utf8(character);
                        break;
                    }
                    case 'U':{
                        uint32_t character;
                        if(!reader.read_hex(8, character)){
                            reader.report_error("Invalid escape sequence");
                            return false;
                        }
                        value += to_utf8(character);
                        break;
                    }
                    default:
                        reader.report_error("Invalid escape sequence");
                        return false;
                }
                break;

            case '\n':
                value += reader.peek();
                if(reader.peek(1) == '\r')
                    value += reader.peek(1);
                reader.new_line();
                break;

            case '\r':
                value += reader.peek();
                if(reader.peek(1) == '\n')
                    value += reader.peek(1);
                reader.new_line();
                break;

            default:
                value += reader.get();
                break;
        }
    }
    return true;
}
//------------------------------------------------------------------------------

bool Parser::field(std::string& value)
{
    return string(value, true);
}
//------------------------------------------------------------------------------

bool Parser::name(std::string& value)
{
    value.clear();

    white_space();

    auto start_pos = reader.save();
    if(reader.peek() == '.')
        value += reader.get();

    if(reader.peek() != '$' &&
       reader.peek() != '_' &&
       !reader.is_letter()
    ){
        reader.restore(start_pos);
        return false;
    }
    value += reader.get();

    while(reader.peek() == '_' ||
          reader.is_letter() ||
          reader.is_digit()
    ){
        value += reader.get();
    }
    return true;
}
//------------------------------------------------------------------------------

bool Parser::parse()
{
    reader.reset();

    if(!start()) return false;
    return !reader.has_error();
}
//------------------------------------------------------------------------------

