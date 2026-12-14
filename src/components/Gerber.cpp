//==============================================================================
// Copyright (C) John-Philip Taylor
// jpt13653903@gmail.com
//
// This file is part of a library
//
// This file is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <http://www.gnu.org/licenses/>
//==============================================================================

#include "Gerber.h"
using namespace gerber;
//------------------------------------------------------------------------------

#include <stdio.h>

#include "gerber/Globals.h"
#include "gerber/Macro.h"

#include "toolbox/FancyPrint.h"
//------------------------------------------------------------------------------

bool equal(const char* s1, const char* s2){
    int j;

    if(!s1 && !s2) return true;
    if(!s1) return false;
    if(!s2) return false;

    for(j = 0; s1[j] && s2[j]; j++){
        if(s1[j] != s2[j]) return false;
    }
    if(s1[j] != s2[j]) return false;
    return true;
}
//------------------------------------------------------------------------------

void Gerber::initialise(){
    buffer = 0;
    length = 0;
    index  = 0;
    name   = 0;

    units          = Unit::Inches;
    start_of_level = false;
    incremental    = false;
    negative       = false;

    format.omit_trailing_zeroes = false;
    format.x_integer            = 6;
    format.x_decimal            = 6;
    format.y_integer            = 6;
    format.y_decimal            = 6;

    levels        = 0;
    last_level    = 0;
    current_level = 0;

    left   =  1e3;
    bottom =  1e3;
    right  = -1e3;
    top    = -1e3;

    offset_a = offset_b = 0.0;
    scale_a  = scale_b  = 1.0;

    macros = 0;
}
//------------------------------------------------------------------------------

void Gerber::cleanup(){
    if(levels) delete levels;

    for(auto& [index, aperture]: apertures){
        delete aperture;
    }
    apertures.clear();

    MacroItem* temp_macro;
    while(macros){
        temp_macro = macros;
        macros     = macros->next;
        delete temp_macro;
    }

    if(name) delete[] name;
}
//------------------------------------------------------------------------------

Gerber::Gerber(){
    initialise();
}
//------------------------------------------------------------------------------

Gerber::~Gerber(){
    cleanup();
}
//------------------------------------------------------------------------------

Gerber::MacroItem::MacroItem(){
    macro = 0;
    next  = 0;
}
//------------------------------------------------------------------------------

Gerber::MacroItem::~MacroItem(){
    if(macro) delete macro;
}
//------------------------------------------------------------------------------

void Gerber::add(Macro* macro){
    MacroItem* temp;

    if(!macro) return;

    temp        = new MacroItem;
    temp->macro = macro;
    temp->next  = macros;
    macros      = temp;
}
//------------------------------------------------------------------------------

Macro* Gerber::find_macro(const char* name){
    MacroItem* temp;

    if(!macros) return 0;

    // Perform a linear search: Fast enough for the given number of macros
    temp = macros;
    while(temp){
        if(equal(temp->macro->name, name)) return temp->macro;
        temp = temp->next;
    }

    return 0;
}
//------------------------------------------------------------------------------

void Gerber::white_space(){
    while(index < length){
        switch(buffer[index]){
            case '\n':
                line_number++;
            case ' ' :
            case '\t':
            case '\r':
                index++;
                break;

            default:
                return;
        }
    }
}
//------------------------------------------------------------------------------

bool Gerber::get_integer(int* integer){
    bool     sign = false;
    unsigned i    = index;

    white_space();

    *integer = 0;

    if(index < length && buffer[index] == '-'){
        sign = true;
        index++;
    }else if(index < length && buffer[index] == '+'){
        index++;
    }

    while(index < length){
        if(buffer[index] >= '0' && buffer[index] <= '9'){
            *integer *= 10;
            *integer += buffer[index] - '0';
            index++;
        }else{
            if(sign) *integer *= -1;
            return (index > i);
        }
    }

    index = i;
    return false;
}
//------------------------------------------------------------------------------

bool Gerber::get_float(double* number){
    int       integer = 0;
    bool      sign    = false;
    double    scale   = 0.1;
    unsigned  i       = index;

    white_space();

    if(index < length && buffer[index] == '-'){
        sign = true;
        index++;
    }else if(index < length && buffer[index] == '+'){
        index++;
    }

    while(index < length){
        if(buffer[index] >= '0' && buffer[index] <= '9'){
            integer *= 10;
            integer += buffer[index] - '0';
            index++;
        }else{
            break;
        }
    }

    *number = integer;

    if(index < length && buffer[index] == '.'){
        index++;
        while(index < length){
            if(buffer[index] >= '0' && buffer[index] <= '9'){
                *number += (buffer[index] - '0') * scale;
                scale *= 0.1;
                index++;
            }else{
                break;
            }
        }
    }

    if(index < length){
        if(sign) *number *= -1.0;
        return (index > i);
    }

    index = i;
    return false;
}
//------------------------------------------------------------------------------

bool Gerber::get_coordinate(double* number, int integer, int decimal){
    int      j;
    int      n    = 0;
    bool     sign = false;
    unsigned i    = index;

    white_space();

    *number = 0;

    if(index < length && buffer[index] == '-'){
        sign = true;
        index++;
    }else if(index < length && buffer[index] == '+'){
        index++;
    }

    while(index < length){
        if(buffer[index] >= '0' && buffer[index] <= '9'){
            *number *= 10;
            *number += buffer[index] - '0';
            index++;
            n++;

        }else if(buffer[index] == '.'){
            index = i;
            return get_float(number);

        }else{
            if(sign) *number *= -1;
            if(format.omit_trailing_zeroes){
                for(j = 0; j < (integer + decimal - n); j++){
                    *number *= 10;
                }
            }
            for(j = 0; j < decimal; j++) *number /= 10;
            if(!n) printf("Line %d - Warning: Ignoring ill-formed coordinate\n", line_number);
            return true;
        }
    }

    index = i;
    return false;
}
//------------------------------------------------------------------------------

bool Gerber::get_string(char* string){
    int      j;
    unsigned i = index;

    white_space();

    j = 0;
    while(index < length){
        switch(buffer[index]){
            case 0:
                printf("Line %d - Error: Null in name not allowed\n", line_number);
                return false;

            case '*':
            case ',':
                string[j] = 0;
                return true;

            default:
                string[j++] = buffer[index++];
                break;
        }
        white_space();
    }

    index = i;
    return false;
}
//------------------------------------------------------------------------------

double Gerber::get_mm(double number){
    if(units == Unit::Inches) number *= 25.4;
    return number;
}
//------------------------------------------------------------------------------

bool Gerber::n_code(){
    unsigned i = index;

    start_of_level = false;

    printf("Line %d - Error: N Code not implemented\n", line_number);

    index = i;
    return false;
}
//------------------------------------------------------------------------------

bool Gerber::g_code(){
    int            code;
    unsigned       i = index;
    Level* level;

    start_of_level = false;

    if(!get_integer(&code)) return false;

    if(!current_level && code != 4){
        level = new Level(current_level, units);
        add(level);
    }

    switch(code){
        case 0: // Move
            current_level->exposure      = Exposure::Off;
            current_level->interpolation = Interpolation::Linear;
            return true;

        case 1: // Linear interpolation 1X scale
            current_level->interpolation = Interpolation::Linear;
            return true;

        case 2: // Clockwise circular
            current_level->interpolation = Interpolation::ClockwiseCircular;
            return true;

        case 3: // Counterclockwise circular
            current_level->interpolation = Interpolation::CounterclockwiseCircular;
            return true;

        case 4: // Ignore block
            while(index < length && buffer[index] != '*') index++;
            index++;
            return (index < length);

        case 10: // Linear interpolation 10X scale
            current_level->interpolation = Interpolation::Linear10X;
            return true;

        case 11: // Linear interpolation 0.1X scale
            current_level->interpolation = Interpolation::Linear0_1X;
            return true;

        case 12: // Linear interpolation 0.01X scale
            current_level->interpolation = Interpolation::Linear0_01X;
            return true;

        case 36: // Turn on Outline Area Fill
            current_level->outline_begin(line_number);
            return true;

        case 37: // Turn off Outline Area Fill
            current_level->outline_end(line_number);
            return true;

        case 54: // Tool prepare
            if(warnings){
                printf("Line %d - Warning: Deprecated code: G54\n", line_number);
            }
            current_level->exposure = Exposure::Off;
            return true;

        case 55: // Flash prepare
            if(warnings){
                printf("Line %d - Warning: Deprecated code: G55\n", line_number);
            }
            current_level->exposure = Exposure::Off;
            return true;

        case 70: // Specify inches
            if(warnings){
                printf("Line %d - Warning: Deprecated code: G70\n", line_number);
            }
                          units = Unit::Inches;
            current_level->units = Unit::Inches;
            return true;

        case 71: // Specify millimeters
            if(warnings){
                printf("Line %d - Warning: Deprecated code: G71\n", line_number);
            }
                          units = Unit::Millimeters;
            current_level->units = Unit::Millimeters;
            return true;

        case 74: // Disable 360 deg circular interpolation
            current_level->multiquadrant = false;
            return true;

        case 75: // Enable 360 deg circular interpolation
            current_level->multiquadrant = true;
            return true;

        case 90: // Specify absolute format
            if(warnings){
                printf("Line %d - Warning: Deprecated code: G90\n", line_number);
            }
            current_level->incremental = false;
            return true;

        case 91: // Specify incremental format
            if(warnings) printf(
                "Line %d - Error: Deprecated code not implemented: G91\n",
                line_number
            );
            return true;

        default:
            printf("Line %d - Error: Unknown G Code: %d\n", line_number, code);
            break;
    }

    index = i;
    return false;
}
//------------------------------------------------------------------------------

bool Gerber::d_code(){
    int               code;
    unsigned          i = index;
    Level*    level;
    Aperture* aperture;

    if(!current_level){
        level = new Level(current_level, units);
        add(level);
    }

    start_of_level = false;

    if(!get_integer(&code)) return false;

    switch(code){
        case 1: // Draw line, exposure on
            current_level->exposure = Exposure::On;
            return true;

        case 2: // Exposure off
            current_level->exposure = Exposure::Off;
            return true;

        case 3: // Flash aperture
            current_level->exposure = Exposure::Flash;
            return true;

        default: // Select aperture
            if(!apertures.contains(code)){
                printf("Line %d - Error: Aperture not defined: D%d\n", line_number, code);
                return false;
            }
            aperture = apertures[code];
            current_level->aperture_select(aperture, line_number);
            return true;
    }

    index = i;
    return false;
}
//------------------------------------------------------------------------------

bool Gerber::m_code(bool* end_of_file){
    int code;

    start_of_level = false;

    if(!get_integer(&code)) return false;

    switch(code){
        case 0: // Program stop
        case 1: // Optional stop
            if(warnings){
                printf("Line %d - Warning: Deprecated code: M%02d\n", line_number, code);
            }
        case 2: // End of program
            if(current_level){
                current_level->exposure = Exposure::Off;
                current_level->run(line_number);
            }
            *end_of_file = true;
            return true;

        default: // Select aperture
            printf("Line %d - Error: Unknown M Code: %d\n", line_number, code);
            return false;
    }
}
//------------------------------------------------------------------------------

bool Gerber::add(Aperture* aperture){
    if(apertures.contains(aperture->code)){
        printf(
            "Line %d - Error: Overloading of apertures not supported: D%d\n",
            line_number,
            aperture->code
        );
        delete aperture;
        return false;
    }

    apertures[aperture->code] = aperture;
    return true;
}
//------------------------------------------------------------------------------

bool Gerber::aperture_circle(int code){
    double d, x, y;
    Aperture* aperture;

    d =  0.0;
    x = -1.0;
    y = -1.0;

    white_space();

    if(index >= length) return false;
    if(buffer[index] != ',') return false;
    index++;

    if(!get_float(&d)) return false;

    white_space();

    if(index >= length) return false;
    if(buffer[index] == 'X'){
        index++;
        if(!get_float(&x)) return false;
        white_space();
        if(index >= length) return false;
        if(buffer[index] == 'X'){
            index++;
            if(!get_float(&y)) return false;
        }
    }

    white_space();

    if(index >= length)      return false;
    if(buffer[index] != '*') return false;
    index++;

    aperture = new Aperture;
    aperture->code = code;
    aperture->circle(get_mm(d));
    if(x > 0.0){
        if(y > 0.0){
            aperture->hole_rectangle(get_mm(x), get_mm(y));
        }else{
            aperture->hole_circle(get_mm(x));
        }
    }
    return add(aperture);
}
//------------------------------------------------------------------------------

bool Gerber::aperture_rectangle(int code){
    double w, h, x, y;
    Aperture* aperture;

    w = h =  0.0;
    x = y = -1.0;

    white_space();

    if(index >= length) return false;
    if(buffer[index] != ',') return false;
    index++;

    if(!get_float(&w)) return false;

    white_space();

    if(index >= length)      return false;
    if(buffer[index] != 'X') return false;
    index++;
    if(!get_float(&h))       return false;

    white_space();

    if(index >= length) return false;
    if(buffer[index] == 'X'){
        index++;
        if(!get_float(&x)) return false;
        white_space();
        if(index >= length) return false;
        if(buffer[index] == 'X'){
            index++;
            if(!get_float(&y)) return false;
        }
    }

    white_space();

    if(index >= length)      return false;
    if(buffer[index] != '*') return false;
    index++;

    aperture = new Aperture;
    aperture->code = code;
    aperture->rectangle(get_mm(w), get_mm(h));
    if(x > 0.0){
        if(y > 0.0){
            aperture->hole_rectangle(get_mm(x), get_mm(y));
        }else{
            aperture->hole_circle(get_mm(x));
        }
    }
    return add(aperture);
}
//------------------------------------------------------------------------------

bool Gerber::aperture_obround(int code){
    double w, h, x, y;
    Aperture* aperture;

    w = h =  0.0;
    x = y = -1.0;

    white_space();

    if(index >= length) return false;
    if(buffer[index] != ',') return false;
    index++;

    if(!get_float(&w)) return false;

    white_space();

    if(index >= length)      return false;
    if(buffer[index] != 'X') return false;
    index++;
    if(!get_float(&h))       return false;

    white_space();

    if(index >= length) return false;
    if(buffer[index] == 'X'){
        index++;
        if(!get_float(&x)) return false;
        white_space();
        if(index >= length) return false;
        if(buffer[index] == 'X'){
            index++;
            if(!get_float(&y)) return false;
        }
    }

    white_space();

    if(index >= length)      return false;
    if(buffer[index] != '*') return false;
    index++;

    aperture = new Aperture;
    aperture->code = code;
    aperture->obround(get_mm(w), get_mm(h));
    if(x > 0.0){
        if(y > 0.0){
            aperture->hole_rectangle(get_mm(x), get_mm(y));
        }else{
            aperture->hole_circle(get_mm(x));
        }
    }
    return add(aperture);
}
//------------------------------------------------------------------------------

bool Gerber::aperture_polygon(int code){
    int    n;
    double w, a, x, y, temp;
    Aperture* aperture;

    n =  0;
    w =  0.0;
    a =  0.0;
    x = -1.0;
    y = -1.0;

    white_space();

    if(index >= length) return false;
    if(buffer[index] != ',') return false;
    index++;

    if(!get_float(&w)) return false;

    white_space();

    if(index >= length)      return false;
    if(buffer[index] != 'X') return false;
    index++;
    if(!get_float(&temp))    return false;
    n = round(temp); // Some Gerbers use floats everywhere, even when it should
                     // actually be an integer...
    white_space();

    if(index >= length) return false;
    if(buffer[index] == 'X'){
        index++;
        if(!get_float(&a)) return false;
        white_space();
        if(index >= length) return false;
        if(buffer[index] == 'X'){
            index++;
            if(!get_float(&x)) return false;
            white_space();
            if(index >= length) return false;
            if(buffer[index] == 'X'){
                index++;
                if(!get_float(&y)) return false;
            }
        }
    }

    white_space();

    if(index >= length)      return false;
    if(buffer[index] != '*') return false;
    index++;


    aperture = new Aperture;
    aperture->code = code;
    aperture->polygon(get_mm(w), n, a);
    if(x > 0.0){
        if(y > 0.0){
            aperture->hole_rectangle(get_mm(x), get_mm(y));
        }else{
            aperture->hole_circle(get_mm(x));
        }
    }
    return add(aperture);
}
//------------------------------------------------------------------------------

bool Gerber::aperture_macro(int code, const char* name){
    int  j;
    bool b;

    Aperture* aperture;
    Macro*    macro;
    double*           temp_modifiers;

    // Variable length array; Null terminated
    double* modifiers        = new double[16];
    int     modifiers_size   = 16;
    int     modifiers_length = 0;

    macro = find_macro(name);
    if(!macro){
        printf("Line %d - Error: Macro not defined: %s\n", line_number, name);
        delete[] modifiers;
        return false;
    }

    if(index >= length){
        delete[] modifiers;
        return false;
    }

    white_space();

    if(buffer[index] != ','){
        aperture       = new Aperture;
        aperture->code = code;
        aperture->use_macro(macro, modifiers, 0);
        delete[] modifiers;
        white_space();
        if(index >= length)      return false;
        if(buffer[index] != '*') return false;
        index++;
        return add(aperture);
    }
    index++;

    if(!get_float(modifiers)){
        delete[] modifiers;
        return false;
    }
    modifiers_length++;

    white_space();

    while(index < length){
        if(buffer[index] == 'X'){
            index++;

            if(modifiers_length == modifiers_size){
                modifiers_size <<= 1;
                temp_modifiers = new double[modifiers_size];
                for(j = 0; j < modifiers_length; j++){
                    temp_modifiers[j] = modifiers[j];
                }
                delete[] modifiers;
                modifiers = temp_modifiers;
            }

            if(!get_float(modifiers+modifiers_length)){
                delete[] modifiers;
                return false;
            }
            modifiers_length++;
        }else{
            break;
        }
        white_space();
    }

    white_space();

    b = false;
    if(index < length && buffer[index] == '*'){
        index++;
        aperture       = new Aperture;
        aperture->code = code;
        aperture->use_macro(macro, modifiers, modifiers_length);
        b = add(aperture);
    }

    delete[] modifiers;

    return b;
}
//------------------------------------------------------------------------------

bool Gerber::aperture_definition(){
    int    code;
    char   aperture_type[0x100];

    start_of_level = false;

    white_space();

    if(index >= length) return false;
    if(buffer[index] != 'D') return false;
    index++;
    if(!get_integer(&code)) return false;

    if(!get_string(aperture_type)) return false;

    if(aperture_type[1]){
        return aperture_macro(code, aperture_type);
    }

    switch(aperture_type[0]){
        case 'C':
            return aperture_circle(code);

        case 'R':
            return aperture_rectangle(code);

        case 'O':
            return aperture_obround(code);

        case 'P':
            return aperture_polygon(code);

        default:
            return aperture_macro(code, aperture_type);
    }

    return false;
}
//------------------------------------------------------------------------------

bool Gerber::aperture_macro(){
    int            j;
    char           name[0x100];
    Macro* macro;

    start_of_level = false;

    if(!get_string(name)) return false;
    for(j = 0; name[j]; j++);

    macro = new Macro;
    macro->name = new char[j+1];
    for(j = 0; name[j]; j++){
        macro->name[j] = name[j];
    }
    macro->name[j] = 0;

    white_space();

    if(index >= length) return false;
    if(buffer[index] != '*') return false;
    index++;

    white_space();

    j = index;
    while(index < length){
        if(buffer[index] == '%'){
            if(macro->load_macro(buffer+j, index-j, units == Unit::Inches)){
                add(macro);
            }else{
                printf("Line %d - Error: Invalid aperture macro\n", line_number);
            }
            return true;
        }
        index++;
        white_space();
    }

    delete macro;
    return false;
}
//------------------------------------------------------------------------------

bool Gerber::axis_select(){
    printf("Line %d - Warning: AxisSelect ignored\n", line_number);

    start_of_level = false;

    white_space();

    while(index < length){
        if(buffer[index] == '%') return true;
        index++;
    }

    return false;
}
//------------------------------------------------------------------------------

bool Gerber::format_statement(){
    start_of_level = false;

    white_space();

    while(index < length-1){
        switch(buffer[index]){
            case 'L':
                format.omit_trailing_zeroes = false;
                break;

            case 'T':
                format.omit_trailing_zeroes = true;
                break;

            case 'A':
                incremental = false;
                break;

            case 'I':
                incremental = true;
                break;

            case 'N':
            case 'G':
            case 'D':
            case 'M':
                index++;
                break;

            case 'X':
                index++;
                format.x_integer = buffer[index] - '0';
                index++;
                format.x_decimal = buffer[index] - '0';
                break;

            case 'Y':
                index++;
                format.y_integer = buffer[index] - '0';
                index++;
                format.y_decimal = buffer[index] - '0';
                break;

            case '*':
                index++;
                return true;

            default:
                printf(
                    "Line %d - Error: Unrecognised FS modifier: %c\n",
                    line_number,
                    buffer[index]
                );
                return false;
        }
        index++;
        white_space();
    }

    return false;
}
//------------------------------------------------------------------------------

bool Gerber::include_file(){
    printf("Line %d - Error: IncludeFile not implemented\n", line_number);

    start_of_level = false;

    while(index < length){
        if(buffer[index] == '%') return true;
        index++;
    }

    return false;
}
//------------------------------------------------------------------------------

bool Gerber::ic(){
    printf("Line %d - Warning: IC Parameter ignored\n", line_number);

    start_of_level = false;

    while(index < length){
        if(buffer[index] == '%') return true;
        index++;
    }

    return false;
}
//------------------------------------------------------------------------------

bool Gerber::image_justify(){
    printf("Line %d - Warning: ImageJustify ignored\n", line_number);

    start_of_level = false;

    while(index < length){
        if(buffer[index] == '%') return true;
        index++;
    }

    return false;
}
//------------------------------------------------------------------------------

bool Gerber::image_name(){
    int  j;
    char new_name[0x100];

    start_of_level = false;

    if(!get_string(new_name)) return false;

    white_space();

    if(index >= length)      return false;
    if(buffer[index] != '*') return false;
    index++;

    if(name) delete[] name;
    for(j = 0; new_name[j]; j++);

    name = new char[j+1];
    for(j = 0; new_name[j]; j++){
        name[j] = new_name[j];
    }
    name[j] = 0;

    return true;
}
//------------------------------------------------------------------------------

bool Gerber::image_offset(){
    printf("Line %d - Error: ImageOffset not implemented\n", line_number);

    start_of_level = false;

    while(index < length){
        if(buffer[index] == '%') return true;
        index++;
    }

    return false;
}
//------------------------------------------------------------------------------

bool Gerber::image_polarity(){

    start_of_level = false;

    white_space();

    if(index >= length-2) return false;
    if(buffer[index  ] == 'P' &&
       buffer[index+1] == 'O' &&
       buffer[index+2] == 'S' ){
    negative = false;

    }else if(buffer[index  ] == 'N' &&
             buffer[index+1] == 'E' &&
             buffer[index+2] == 'G' ){
        negative = true;

    }else{
        printf("Line %d - Error: Unknown Image Polarity\n", line_number);
        return false;
    }
    index += 3;

    white_space();

    if(index >= length) return false;

    if(buffer[index] != '*') return false;
    index += 1;
    return true;
}
//------------------------------------------------------------------------------

bool Gerber::image_rotation(){
    printf("Line %d - Warning: ImageRotation not implemented\n", line_number);

    start_of_level = false;

    while(index < length){
        if(buffer[index] == '*'){
            index++;
            return true;
        }
        index++;
    }

    return false;
}
//------------------------------------------------------------------------------

void Gerber::add(Level* level){
    if(current_level){
        current_level->exposure = Exposure::Off;
        current_level->run(line_number);
    }

    if(levels){
        last_level->next = level;
    }else{
        levels = level;
    }

    last_level    = level;
    current_level = level;
}
//------------------------------------------------------------------------------

bool Gerber::knockout(){
    printf("Line %d - Error: Knockout not implemented\n", line_number);
    return false;
}
//------------------------------------------------------------------------------

bool Gerber::level_name(){
    char           name[0x100];
    Level* level;

    if(!get_string(name))     return false;

    white_space();

    if(index >= length)      return false;
    if(buffer[index] != '*') return false;
    index++;

    if(!start_of_level){
        level = new Level(current_level, units);
        level->set_name(name);
        add(level);

    }else{
        current_level->set_name(name);
    }
    start_of_level = true;

    return true;
}
//------------------------------------------------------------------------------

bool Gerber::level_polarity(){
    Level* level;

    if(!start_of_level){
        level = new Level(current_level, units);
        add(level);
    }
    start_of_level = true;

    white_space();

    if(index >= length) return false;
    switch(buffer[index]){
        case 'C':
            current_level->negative = true;
            break;

        case 'D':
            current_level->negative = false;
            break;

        default:
            printf(
                "Line %d - Error: Unknown level polarity: %c\n",
                line_number,
                buffer[index]
            );
            return false;
    }
    index++;

    white_space();

    if(index >= length)      return false;
    if(buffer[index] != '*') return false;
    index++;

    return true;
}
//------------------------------------------------------------------------------

bool Gerber::mirror_image(){
    printf("Line %d - Warning: MirrorImage not implemented\n", line_number);

    start_of_level = false;

    while(index < length){
        if(buffer[index] == '*'){
            index++;
            return true;
        }
        index++;
    }

    return false;
}
//------------------------------------------------------------------------------

bool Gerber::mode(){
    start_of_level = false;

    white_space();

    while(index < length-1){
        if(buffer[index] == 'I' && buffer[index+1] == 'N'){
            units = Unit::Inches;
            index += 2;

        }else if(buffer[index] == 'M' && buffer[index+1] == 'M'){
            units = Unit::Millimeters;
            index += 2;

        }else if(buffer[index] == '*'){
            if(current_level) current_level->units = units;
            index++;
            return true;

        }else{
            printf(
                "Line %d - Error: Unrecognised MO modifier: %c\n",
                line_number,
                buffer[index]
            );
            return false;
        }
        white_space();
    }

    return false;
}
//------------------------------------------------------------------------------

bool Gerber::offset(){
    double d;

    start_of_level = false;

    white_space();

    while(index < length){
        switch(buffer[index]){
            case 'A':
                index++;
                if(!get_coordinate(&d, 5, 5)) return false;
                offset_a = d;
                break;

            case 'B':
                index++;
                if(!get_coordinate(&d, 5, 5)) return false;
                offset_b = d;
                break;

            case '*':
                index++;
                if(offset_a != 0.0 || offset_b != 0.0){
                    printf("Line %d - Warning: Offsets ignored\n", line_number);
                }
                return true;

            default:
                printf(
                    "Line %d - Error: Unrecognised Offset Modifier: %c\n",
                    line_number,
                    buffer[index]
                );
                return false;
        }
        white_space();
    }

    return false;
}
//------------------------------------------------------------------------------

bool Gerber::plot_film(){
    printf("Line %d - Error: PlotFilm not implemented\n", line_number);

    start_of_level = false;

    while(index < length){
        if(buffer[index] == '%') return true;
        index++;
    }

    return false;
}
//------------------------------------------------------------------------------

bool Gerber::scale_factor(){
    double d;

    start_of_level = false;

    white_space();

    while(index < length){
        switch(buffer[index]){
            case 'A':
                index++;
                if(!get_float(&d)) return false;
                scale_a = d;
                break;

            case 'B':
                index++;
                if(!get_float(&d)) return false;
                scale_b = d;
                break;

            case '*':
                index++;
                if(scale_b != 1.0 || scale_b != 1.0){
                    printf("Line %d - Warning: Scale Factor ignored\n", line_number);
                }
                return true;

            default:
                printf(
                    "Line %d - Error: Unrecognised Scale Factor Modifier: %c\n",
                    line_number,
                    buffer[index]
                );
                return false;
        }
        white_space();
    }

    return false;
}
//------------------------------------------------------------------------------

bool Gerber::step_and_repeat(){
    int            x, y;
    double         i, j;
    Level* level;

    if(!start_of_level){
        level = new Level(current_level, units);
        add(level);
    }
    start_of_level = true;

    x = y = 1;
    i = j = 0.0;

    white_space();

    while(index < length){
        switch(buffer[index]){
            case 'X':
                index++;
                if(!get_integer(&x)) return false;
                break;

            case 'Y':
                index++;
                if(!get_integer(&y)) return false;
                break;

            case 'I':
                index++;
                if(!get_float(&i)) return false;
                break;

            case 'J':
                index++;
                if(!get_float(&j)) return false;
                break;

            case '*':
                index++;
                current_level->count_x = x;
                current_level->count_y = y;
                current_level->step_x  = get_mm(i);
                current_level->step_y  = get_mm(j);
                return true;

            default:
                printf(
                    "Line %d - Error: Unrecognised Step-and-Repeat Modifier: %c\n",
                    line_number,
                    buffer[index]
                );
                return false;
        }
        white_space();
    }

    return false;
}
//------------------------------------------------------------------------------

bool Gerber::Attribute(){
    while(index < length){
        if(buffer[index] == '*'){
            index++;
            return true;
        }
        index++;
    }
    return false;
}
//------------------------------------------------------------------------------

bool Gerber::parameter(char delimiter){
    unsigned i = index;

    white_space();

    while(index < length-1){
        if(buffer[index] == 'A' && buffer[index+1] == 'D'){
            index += 2;
            if(!aperture_definition()) return false;

        }else if(buffer[index] == 'A' && buffer[index+1] == 'M'){
            index += 2;
            if(!aperture_macro()) return false;

        }else if(buffer[index] == 'A' && buffer[index+1] == 'S'){
            if(warnings){
                printf("Line %d - Warning: Deprecated command: AS\n", line_number);
            }
            index += 2;
            if(!axis_select()) return false;

        }else if(buffer[index] == 'F' && buffer[index+1] == 'S'){
            index += 2;
            if(!format_statement()) return false;

        }else if(buffer[index] == 'I' && buffer[index+1] == 'C'){
            index += 2;
            if(!ic()) return false;

        }else if(buffer[index] == 'I' && buffer[index+1] == 'F'){
            index += 2;
            if(!include_file()) return false;

        }else if(buffer[index] == 'I' && buffer[index+1] == 'J'){
            index += 2;
            if(!image_justify()) return false;

        }else if(buffer[index] == 'I' && buffer[index+1] == 'N'){
            if(warnings){
                printf("Line %d - Warning: Deprecated command: IN\n", line_number);
            }
            index += 2;
            if(!image_name()) return false;

        }else if(buffer[index] == 'I' && buffer[index+1] == 'O'){
            index += 2;
            if(!image_offset()) return false;

        }else if(buffer[index] == 'I' && buffer[index+1] == 'P'){
            if(warnings){
                printf("Line %d - Warning: Deprecated command: IP\n", line_number);
            }
            index += 2;
            if(!image_polarity()) return false;

        }else if(buffer[index] == 'I' && buffer[index+1] == 'R'){
            if(warnings){
                printf("Line %d - Warning: Deprecated command: IR\n", line_number);
            }
            index += 2;
            if(!image_rotation()) return false;

        }else if(buffer[index] == 'K' && buffer[index+1] == 'O'){
            index += 2;
            if(!knockout()) return false;

        }else if(buffer[index] == 'L' && buffer[index+1] == 'N'){
            if(warnings){
                printf("Line %d - Warning: Deprecated command: LN\n", line_number);
            }
            index += 2;
            if(!level_name()) return false;

        }else if(buffer[index] == 'L' && buffer[index+1] == 'P'){
            index += 2;
            if(!level_polarity()) return false;

        }else if(buffer[index] == 'M' && buffer[index+1] == 'I'){
            if(warnings){
                printf("Line %d - Warning: Deprecated command: MI\n", line_number);
            }
            index += 2;
            if(!mirror_image()) return false;

        }else if(buffer[index] == 'M' && buffer[index+1] == 'O'){
            index += 2;
            if(!mode()) return false;

        }else if(buffer[index] == 'O' && buffer[index+1] == 'F'){
            if(warnings){
                printf("Line %d - Warning: Deprecated command: OF\n", line_number);
            }
            index += 2;
            if(!offset()) return false;

        }else if(buffer[index] == 'P' && buffer[index+1] == 'F'){
            index += 2;
            if(!plot_film()) return false;

        }else if(buffer[index] == 'S' && buffer[index+1] == 'F'){
            if(warnings){
                printf("Line %d - Warning: Deprecated command: SF\n", line_number);
            }
            index += 2;
            if(!scale_factor()) return false;

        }else if(buffer[index] == 'S' && buffer[index+1] == 'R'){
            index += 2;
            if(!step_and_repeat()) return false;

        }else if(buffer[index] == 'T' && buffer[index+1] == 'A'){
            index += 2;
            if(!Attribute()) return false; // Aperture Attribute

        }else if(buffer[index] == 'T' && buffer[index+1] == 'D'){
            index += 2;
            if(!Attribute()) return false; // Delete Attribute

        }else if(buffer[index] == 'T' && buffer[index+1] == 'F'){
            index += 2;
            if(!Attribute()) return false; // File Attribute

        }else if(buffer[index] == 'T' && buffer[index+1] == 'O'){
            index += 2;
            if(!Attribute()) return false; // Object Attribute

        }else if(buffer[index] == delimiter){
            index++;
            return true;

        }else{
            printf(
                "Line %d - Error: Unknown parameter: %c%c\n",
                line_number,
                buffer[index],
                buffer[index+1]
            );
            return false;
        }
        white_space();
    }

    printf("Line %d - Error: Parameter Block without end-delimiter\n", line_number);

    index = i;
    return false;
}
//------------------------------------------------------------------------------

void Gerber::set_bbox(){
    Level* temp = levels;

    double l, b, r, t, w, h;

    if(!temp) left = bottom = right = top = 0.0;

    while(temp){
        l = temp->left;
        b = temp->bottom;
        r = temp->right;
        t = temp->top;

        w = r-l;
        h = t-b;

        if(temp->count_x > 1){
            r = l + temp->step_x*(temp->count_x-1) + w;
        }

        if(temp->count_y > 1){
            t = b + temp->step_y*(temp->count_y-1) + h;
        }

        if(left   > l) left   = l;
        if(bottom > b) bottom = b;
        if(right  < r) right  = r;
        if(top    < t) top    = t;

        temp = temp->next;
    }
}
//------------------------------------------------------------------------------

bool Gerber::get_gerber(){
    bool   end_of_file;
    double d;

    white_space();

    while(index < length){
        switch(buffer[index]){
            case 'N':
                index++;
                if(!n_code()) return false;
                break;

            case 'G':
                index++;
                if(!g_code()) return false;
                break;

            case 'D':
                index++;
                if(!d_code()) return false;
                break;

            case 'M':
                index++;
                if(!m_code(&end_of_file)) return false;
                if(end_of_file){
                    set_bbox();
                    return true;
                }
                break;

            case 'X':
                index++;
                if(!get_coordinate(&d, format.x_integer, format.x_decimal)) return false;
                if(!current_level) add(new Level(0, units));
                current_level->X = d;
                break;

            case 'Y':
                index++;
                if(!get_coordinate(&d, format.y_integer, format.y_decimal)) return false;
                if(!current_level) add(new Level(0, units));
                current_level->Y = d;
                break;

            case 'I':
                index++;
                if(!get_coordinate(&d, format.x_integer, format.x_decimal)) return false;
                if(!current_level) add(new Level(0, units));
                current_level->I = d;
                break;

            case 'J':
                index++;
                if(!get_coordinate(&d, format.y_integer, format.y_decimal)) return false;
                if(!current_level) add(new Level(0, units));
                current_level->J = d;
                break;

            case '*':
                index++;
                if(current_level) current_level->run(line_number);
                break;

            case '\n':
                line_number++;
            case ' ' :
            case '\t':
            case '\r':
                index++;
                break;

            default:
                index++;
                if(!parameter(buffer[index-1])) return false;
                break;

        }
        white_space();
    }

    printf("Line %d - Error: No end-of-file code\n", line_number);
    return false;
}
//------------------------------------------------------------------------------

void Gerber::clear(){
    cleanup   ();
    initialise();
}
//------------------------------------------------------------------------------

bool Gerber::load_gerber(const char* file_name){
    bool b;

    start_of_level = false;

    if(file.open(file_name, toolbox::FileWrapper::Access::Read)){
        length      = file.get_size();
        buffer      = new char[length];
        index       = 0;
        line_number = 1;
        file.read(buffer, length);
        file.close();
        b = get_gerber();
        delete[] buffer;
        return b;

    }else{
        error("%s", toolbox::get_error_string(GetLastError()));
    }

    return false;
}
//------------------------------------------------------------------------------
