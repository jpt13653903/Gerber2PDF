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

    units        = Unit::Inches;
    startOfLevel = false;
    incremental  = false;
    negative     = false;

    format.omitTrailingZeroes = false;
    format.xInteger           = 6;
    format.xDecimal           = 6;
    format.yInteger           = 6;
    format.yDecimal           = 6;

    levels       = 0;
    lastLevel    = 0;
    currentLevel = 0;

    left   =  1e3;
    bottom =  1e3;
    right  = -1e3;
    top    = -1e3;

    offsetA = offsetB = 0.0;
    scaleA  = scaleB  = 1.0;

    macros = 0;
}
//------------------------------------------------------------------------------

void Gerber::cleanup(){
    if(levels) delete levels;

    for(auto& [index, aperture]: apertures){
        delete aperture;
    }
    apertures.clear();

    MacroItem* tempMacro;
    while(macros){
        tempMacro = macros;
        macros    = macros->next;
        delete tempMacro;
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

Macro* Gerber::findMacro(const char* name){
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

void Gerber::whiteSpace(){
    while(index < length){
        switch(buffer[index]){
            case '\n':
                lineNumber++;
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

bool Gerber::getInteger(int* integer){
    bool     sign = false;
    unsigned i    = index;

    whiteSpace();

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

bool Gerber::getFloat(double* number){
    int       integer = 0;
    bool      sign    = false;
    double    scale   = 0.1;
    unsigned  i       = index;

    whiteSpace();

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

bool Gerber::getCoordinate(double* number, int integer, int decimal){
    int      j;
    int      n    = 0;
    bool     sign = false;
    unsigned i    = index;

    whiteSpace();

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
            return getFloat(number);

        }else{
            if(sign) *number *= -1;
            if(format.omitTrailingZeroes){
                for(j = 0; j < (integer + decimal - n); j++){
                    *number *= 10;
                }
            }
            for(j = 0; j < decimal; j++) *number /= 10;
            if(!n) printf("Line %d - Warning: Ignoring ill-formed coordinate\n", lineNumber);
            return true;
        }
    }

    index = i;
    return false;
}
//------------------------------------------------------------------------------

bool Gerber::getString(char* string){
    int      j;
    unsigned i = index;

    whiteSpace();

    j = 0;
    while(index < length){
        switch(buffer[index]){
            case 0:
                printf("Line %d - Error: Null in name not allowed\n", lineNumber);
                return false;

            case '*':
            case ',':
                string[j] = 0;
                return true;

            default:
                string[j++] = buffer[index++];
                break;
        }
        whiteSpace();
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

bool Gerber::nCode(){
    unsigned i = index;

    startOfLevel = false;

    printf("Line %d - Error: N Code not implemented\n", lineNumber);

    index = i;
    return false;
}
//------------------------------------------------------------------------------

bool Gerber::gCode(){
    int            code;
    unsigned       i = index;
    Level* level;

    startOfLevel = false;

    if(!getInteger(&code)) return false;

    if(!currentLevel && code != 4){
        level = new Level(currentLevel, units);
        add(level);
    }

    switch(code){
        case 0: // Move
            currentLevel->exposure      = Exposure::Off;
            currentLevel->interpolation = Interpolation::Linear;
            return true;

        case 1: // Linear interpolation 1X scale
            currentLevel->interpolation = Interpolation::Linear;
            return true;

        case 2: // Clockwise circular
            currentLevel->interpolation = Interpolation::ClockwiseCircular;
            return true;

        case 3: // Counterclockwise circular
            currentLevel->interpolation = Interpolation::CounterclockwiseCircular;
            return true;

        case 4: // Ignore block
            while(index < length && buffer[index] != '*') index++;
            index++;
            return (index < length);

        case 10: // Linear interpolation 10X scale
            currentLevel->interpolation = Interpolation::Linear10X;
            return true;

        case 11: // Linear interpolation 0.1X scale
            currentLevel->interpolation = Interpolation::Linear0_1X;
            return true;

        case 12: // Linear interpolation 0.01X scale
            currentLevel->interpolation = Interpolation::Linear0_01X;
            return true;

        case 36: // Turn on Outline Area Fill
            currentLevel->outlineBegin(lineNumber);
            return true;

        case 37: // Turn off Outline Area Fill
            currentLevel->outlineEnd(lineNumber);
            return true;

        case 54: // Tool prepare
            if(warnings){
                printf("Line %d - Warning: Deprecated code: G54\n", lineNumber);
            }
            currentLevel->exposure = Exposure::Off;
            return true;

        case 55: // Flash prepare
            if(warnings){
                printf("Line %d - Warning: Deprecated code: G55\n", lineNumber);
            }
            currentLevel->exposure = Exposure::Off;
            return true;

        case 70: // Specify inches
            if(warnings){
                printf("Line %d - Warning: Deprecated code: G70\n", lineNumber);
            }
                          units = Unit::Inches;
            currentLevel->units = Unit::Inches;
            return true;

        case 71: // Specify millimeters
            if(warnings){
                printf("Line %d - Warning: Deprecated code: G71\n", lineNumber);
            }
                          units = Unit::Millimeters;
            currentLevel->units = Unit::Millimeters;
            return true;

        case 74: // Disable 360 deg circular interpolation
            currentLevel->multiquadrant = false;
            return true;

        case 75: // Enable 360 deg circular interpolation
            currentLevel->multiquadrant = true;
            return true;

        case 90: // Specify absolute format
            if(warnings){
                printf("Line %d - Warning: Deprecated code: G90\n", lineNumber);
            }
            currentLevel->incremental = false;
            return true;

        case 91: // Specify incremental format
            if(warnings) printf(
                "Line %d - Error: Deprecated code not implemented: G91\n",
                lineNumber
            );
            return true;

        default:
            printf("Line %d - Error: Unknown G Code: %d\n", lineNumber, code);
            break;
    }

    index = i;
    return false;
}
//------------------------------------------------------------------------------

bool Gerber::dCode(){
    int               code;
    unsigned          i = index;
    Level*    level;
    Aperture* aperture;

    if(!currentLevel){
        level = new Level(currentLevel, units);
        add(level);
    }

    startOfLevel = false;

    if(!getInteger(&code)) return false;

    switch(code){
        case 1: // Draw line, exposure on
            currentLevel->exposure = Exposure::On;
            return true;

        case 2: // Exposure off
            currentLevel->exposure = Exposure::Off;
            return true;

        case 3: // Flash aperture
            currentLevel->exposure = Exposure::Flash;
            return true;

        default: // Select aperture
            if(!apertures.contains(code)){
                printf("Line %d - Error: Aperture not defined: D%d\n", lineNumber, code);
                return false;
            }
            aperture = apertures[code];
            currentLevel->apertureSelect(aperture, lineNumber);
            return true;
    }

    index = i;
    return false;
}
//------------------------------------------------------------------------------

bool Gerber::mCode(bool* endOfFile){
    int code;

    startOfLevel = false;

    if(!getInteger(&code)) return false;

    switch(code){
        case 0: // Program stop
        case 1: // Optional stop
            if(warnings){
                printf("Line %d - Warning: Deprecated code: M%02d\n", lineNumber, code);
            }
        case 2: // End of program
            if(currentLevel){
                currentLevel->exposure = Exposure::Off;
                currentLevel->run(lineNumber);
            }
            *endOfFile = true;
            return true;

        default: // Select aperture
            printf("Line %d - Error: Unknown M Code: %d\n", lineNumber, code);
            return false;
    }
}
//------------------------------------------------------------------------------

bool Gerber::add(Aperture* aperture){
    if(apertures.contains(aperture->code)){
        printf(
            "Line %d - Error: Overloading of apertures not supported: D%d\n",
            lineNumber,
            aperture->code
        );
        delete aperture;
        return false;
    }

    apertures[aperture->code] = aperture;
    return true;
}
//------------------------------------------------------------------------------

bool Gerber::apertureCircle(int code){
    double d, x, y;
    Aperture* aperture;

    d =  0.0;
    x = -1.0;
    y = -1.0;

    whiteSpace();

    if(index >= length) return false;
    if(buffer[index] != ',') return false;
    index++;

    if(!getFloat(&d)) return false;

    whiteSpace();

    if(index >= length) return false;
    if(buffer[index] == 'X'){
        index++;
        if(!getFloat(&x)) return false;
        whiteSpace();
        if(index >= length) return false;
        if(buffer[index] == 'X'){
            index++;
            if(!getFloat(&y)) return false;
        }
    }

    whiteSpace();

    if(index >= length)      return false;
    if(buffer[index] != '*') return false;
    index++;

    aperture = new Aperture;
    aperture->code = code;
    aperture->circle(get_mm(d));
    if(x > 0.0){
        if(y > 0.0){
            aperture->holeRectangle(get_mm(x), get_mm(y));
        }else{
            aperture->holeCircle(get_mm(x));
        }
    }
    return add(aperture);
}
//------------------------------------------------------------------------------

bool Gerber::apertureRectangle(int code){
    double w, h, x, y;
    Aperture* aperture;

    w = h =  0.0;
    x = y = -1.0;

    whiteSpace();

    if(index >= length) return false;
    if(buffer[index] != ',') return false;
    index++;

    if(!getFloat(&w)) return false;

    whiteSpace();

    if(index >= length)      return false;
    if(buffer[index] != 'X') return false;
    index++;
    if(!getFloat(&h))        return false;

    whiteSpace();

    if(index >= length) return false;
    if(buffer[index] == 'X'){
        index++;
        if(!getFloat(&x)) return false;
        whiteSpace();
        if(index >= length) return false;
        if(buffer[index] == 'X'){
            index++;
            if(!getFloat(&y)) return false;
        }
    }

    whiteSpace();

    if(index >= length)      return false;
    if(buffer[index] != '*') return false;
    index++;

    aperture = new Aperture;
    aperture->code = code;
    aperture->rectangle(get_mm(w), get_mm(h));
    if(x > 0.0){
        if(y > 0.0){
            aperture->holeRectangle(get_mm(x), get_mm(y));
        }else{
            aperture->holeCircle(get_mm(x));
        }
    }
    return add(aperture);
}
//------------------------------------------------------------------------------

bool Gerber::apertureObround(int code){
    double w, h, x, y;
    Aperture* aperture;

    w = h =  0.0;
    x = y = -1.0;

    whiteSpace();

    if(index >= length) return false;
    if(buffer[index] != ',') return false;
    index++;

    if(!getFloat(&w)) return false;

    whiteSpace();

    if(index >= length)      return false;
    if(buffer[index] != 'X') return false;
    index++;
    if(!getFloat(&h))        return false;

    whiteSpace();

    if(index >= length) return false;
    if(buffer[index] == 'X'){
        index++;
        if(!getFloat(&x)) return false;
        whiteSpace();
        if(index >= length) return false;
        if(buffer[index] == 'X'){
            index++;
            if(!getFloat(&y)) return false;
        }
    }

    whiteSpace();

    if(index >= length)      return false;
    if(buffer[index] != '*') return false;
    index++;

    aperture = new Aperture;
    aperture->code = code;
    aperture->obround(get_mm(w), get_mm(h));
    if(x > 0.0){
        if(y > 0.0){
            aperture->holeRectangle(get_mm(x), get_mm(y));
        }else{
            aperture->holeCircle(get_mm(x));
        }
    }
    return add(aperture);
}
//------------------------------------------------------------------------------

bool Gerber::aperturePolygon(int code){
    int    n;
    double w, a, x, y, temp;
    Aperture* aperture;

    n =  0;
    w =  0.0;
    a =  0.0;
    x = -1.0;
    y = -1.0;

    whiteSpace();

    if(index >= length) return false;
    if(buffer[index] != ',') return false;
    index++;

    if(!getFloat(&w)) return false;

    whiteSpace();

    if(index >= length)      return false;
    if(buffer[index] != 'X') return false;
    index++;
    if(!getFloat(&temp))     return false;
    n = round(temp); // Some Gerbers use floats everywhere, even when it should
                     // actually be an integer...
    whiteSpace();

    if(index >= length) return false;
    if(buffer[index] == 'X'){
        index++;
        if(!getFloat(&a)) return false;
        whiteSpace();
        if(index >= length) return false;
        if(buffer[index] == 'X'){
            index++;
            if(!getFloat(&x)) return false;
            whiteSpace();
            if(index >= length) return false;
            if(buffer[index] == 'X'){
                index++;
                if(!getFloat(&y)) return false;
            }
        }
    }

    whiteSpace();

    if(index >= length)      return false;
    if(buffer[index] != '*') return false;
    index++;


    aperture = new Aperture;
    aperture->code = code;
    aperture->polygon(get_mm(w), n, a);
    if(x > 0.0){
        if(y > 0.0){
            aperture->holeRectangle(get_mm(x), get_mm(y));
        }else{
            aperture->holeCircle(get_mm(x));
        }
    }
    return add(aperture);
}
//------------------------------------------------------------------------------

bool Gerber::apertureMacro(int code, const char* name){
    int  j;
    bool b;

    Aperture* aperture;
    Macro*    macro;
    double*           tempModifiers;

    // Variable length array; Null terminated
    double* modifiers       = new double[16];
    int     modifiersSize   = 16;
    int     modifiersLength = 0;

    macro = findMacro(name);
    if(!macro){
        printf("Line %d - Error: Macro not defined: %s\n", lineNumber, name);
        delete[] modifiers;
        return false;
    }

    if(index >= length){
        delete[] modifiers;
        return false;
    }

    whiteSpace();

    if(buffer[index] != ','){
        aperture       = new Aperture;
        aperture->code = code;
        aperture->useMacro(macro, modifiers, 0);
        delete[] modifiers;
        whiteSpace();
        if(index >= length)      return false;
        if(buffer[index] != '*') return false;
        index++;
        return add(aperture);
    }
    index++;

    if(!getFloat(modifiers)){
        delete[] modifiers;
        return false;
    }
    modifiersLength++;

    whiteSpace();

    while(index < length){
        if(buffer[index] == 'X'){
            index++;

            if(modifiersLength == modifiersSize){
                modifiersSize <<= 1;
                tempModifiers = new double[modifiersSize];
                for(j = 0; j < modifiersLength; j++){
                    tempModifiers[j] = modifiers[j];
                }
                delete[] modifiers;
                modifiers = tempModifiers;
            }

            if(!getFloat(modifiers+modifiersLength)){
                delete[] modifiers;
                return false;
            }
            modifiersLength++;
        }else{
            break;
        }
        whiteSpace();
    }

    whiteSpace();

    b = false;
    if(index < length && buffer[index] == '*'){
        index++;
        aperture       = new Aperture;
        aperture->code = code;
        aperture->useMacro(macro, modifiers, modifiersLength);
        b = add(aperture);
    }

    delete[] modifiers;

    return b;
}
//------------------------------------------------------------------------------

bool Gerber::apertureDefinition(){
    int    code;
    char   apertureType[0x100];

    startOfLevel = false;

    whiteSpace();

    if(index >= length) return false;
    if(buffer[index] != 'D') return false;
    index++;
    if(!getInteger(&code)) return false;

    if(!getString(apertureType)) return false;

    if(apertureType[1]){
        return apertureMacro(code, apertureType);
    }

    switch(apertureType[0]){
        case 'C':
            return apertureCircle(code);

        case 'R':
            return apertureRectangle(code);

        case 'O':
            return apertureObround(code);

        case 'P':
            return aperturePolygon(code);

        default:
            return apertureMacro(code, apertureType);
    }

    return false;
}
//------------------------------------------------------------------------------

bool Gerber::apertureMacro(){
    int            j;
    char           name[0x100];
    Macro* macro;

    startOfLevel = false;

    if(!getString(name)) return false;
    for(j = 0; name[j]; j++);

    macro = new Macro;
    macro->name = new char[j+1];
    for(j = 0; name[j]; j++){
        macro->name[j] = name[j];
    }
    macro->name[j] = 0;

    whiteSpace();

    if(index >= length) return false;
    if(buffer[index] != '*') return false;
    index++;

    whiteSpace();

    j = index;
    while(index < length){
        if(buffer[index] == '%'){
            if(macro->loadMacro(buffer+j, index-j, units == Unit::Inches)){
                add(macro);
            }else{
                printf("Line %d - Error: Invalid aperture macro\n", lineNumber);
            }
            return true;
        }
        index++;
        whiteSpace();
    }

    delete macro;
    return false;
}
//------------------------------------------------------------------------------

bool Gerber::axisSelect(){
    printf("Line %d - Warning: AxisSelect ignored\n", lineNumber);

    startOfLevel = false;

    whiteSpace();

    while(index < length){
        if(buffer[index] == '%') return true;
        index++;
    }

    return false;
}
//------------------------------------------------------------------------------

bool Gerber::formatStatement(){
    startOfLevel = false;

    whiteSpace();

    while(index < length-1){
        switch(buffer[index]){
            case 'L':
                format.omitTrailingZeroes = false;
                break;

            case 'T':
                format.omitTrailingZeroes = true;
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
                format.xInteger = buffer[index] - '0';
                index++;
                format.xDecimal = buffer[index] - '0';
                break;

            case 'Y':
                index++;
                format.yInteger = buffer[index] - '0';
                index++;
                format.yDecimal = buffer[index] - '0';
                break;

            case '*':
                index++;
                return true;

            default:
                printf(
                    "Line %d - Error: Unrecognised FS modifier: %c\n",
                    lineNumber,
                    buffer[index]
                );
                return false;
        }
        index++;
        whiteSpace();
    }

    return false;
}
//------------------------------------------------------------------------------

bool Gerber::includeFile(){
    printf("Line %d - Error: IncludeFile not implemented\n", lineNumber);

    startOfLevel = false;

    while(index < length){
        if(buffer[index] == '%') return true;
        index++;
    }

    return false;
}
//------------------------------------------------------------------------------

bool Gerber::ic(){
    printf("Line %d - Warning: IC Parameter ignored\n", lineNumber);

    startOfLevel = false;

    while(index < length){
        if(buffer[index] == '%') return true;
        index++;
    }

    return false;
}
//------------------------------------------------------------------------------

bool Gerber::imageJustify(){
    printf("Line %d - Warning: ImageJustify ignored\n", lineNumber);

    startOfLevel = false;

    while(index < length){
        if(buffer[index] == '%') return true;
        index++;
    }

    return false;
}
//------------------------------------------------------------------------------

bool Gerber::imageName(){
    int  j;
    char newName[0x100];

    startOfLevel = false;

    if(!getString(newName)) return false;

    whiteSpace();

    if(index >= length)      return false;
    if(buffer[index] != '*') return false;
    index++;

    if(name) delete[] name;
    for(j = 0; newName[j]; j++);

    name = new char[j+1];
    for(j = 0; newName[j]; j++){
        name[j] = newName[j];
    }
    name[j] = 0;

    return true;
}
//------------------------------------------------------------------------------

bool Gerber::imageOffset(){
    printf("Line %d - Error: ImageOffset not implemented\n", lineNumber);

    startOfLevel = false;

    while(index < length){
        if(buffer[index] == '%') return true;
        index++;
    }

    return false;
}
//------------------------------------------------------------------------------

bool Gerber::imagePolarity(){

    startOfLevel = false;

    whiteSpace();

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
        printf("Line %d - Error: Unknown Image Polarity\n", lineNumber);
        return false;
    }
    index += 3;

    whiteSpace();

    if(index >= length) return false;

    if(buffer[index] != '*') return false;
    index += 1;
    return true;
}
//------------------------------------------------------------------------------

bool Gerber::imageRotation(){
    printf("Line %d - Warning: ImageRotation not implemented\n", lineNumber);

    startOfLevel = false;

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
    if(currentLevel){
        currentLevel->exposure = Exposure::Off;
        currentLevel->run(lineNumber);
    }

    if(levels){
        lastLevel->next = level;
    }else{
        levels = level;
    }

    lastLevel    = level;
    currentLevel = level;
}
//------------------------------------------------------------------------------

bool Gerber::knockout(){
    printf("Line %d - Error: Knockout not implemented\n", lineNumber);
    return false;
}
//------------------------------------------------------------------------------

bool Gerber::levelName(){
    char           name[0x100];
    Level* level;

    if(!getString(name))     return false;

    whiteSpace();

    if(index >= length)      return false;
    if(buffer[index] != '*') return false;
    index++;

    if(!startOfLevel){
        level = new Level(currentLevel, units);
        level->setName(name);
        add(level);

    }else{
        currentLevel->setName(name);
    }
    startOfLevel = true;

    return true;
}
//------------------------------------------------------------------------------

bool Gerber::levelPolarity(){
    Level* level;

    if(!startOfLevel){
        level = new Level(currentLevel, units);
        add(level);
    }
    startOfLevel = true;

    whiteSpace();

    if(index >= length) return false;
    switch(buffer[index]){
        case 'C':
            currentLevel->negative = true;
            break;

        case 'D':
            currentLevel->negative = false;
            break;

        default:
            printf(
                "Line %d - Error: Unknown level polarity: %c\n",
                lineNumber,
                buffer[index]
            );
            return false;
    }
    index++;

    whiteSpace();

    if(index >= length)      return false;
    if(buffer[index] != '*') return false;
    index++;

    return true;
}
//------------------------------------------------------------------------------

bool Gerber::mirrorImage(){
    printf("Line %d - Warning: MirrorImage not implemented\n", lineNumber);

    startOfLevel = false;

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
    startOfLevel = false;

    whiteSpace();

    while(index < length-1){
        if(buffer[index] == 'I' && buffer[index+1] == 'N'){
            units = Unit::Inches;
            index += 2;

        }else if(buffer[index] == 'M' && buffer[index+1] == 'M'){
            units = Unit::Millimeters;
            index += 2;

        }else if(buffer[index] == '*'){
            if(currentLevel) currentLevel->units = units;
            index++;
            return true;

        }else{
            printf(
                "Line %d - Error: Unrecognised MO modifier: %c\n",
                lineNumber,
                buffer[index]
            );
            return false;
        }
        whiteSpace();
    }

    return false;
}
//------------------------------------------------------------------------------

bool Gerber::offset(){
    double d;

    startOfLevel = false;

    whiteSpace();

    while(index < length){
        switch(buffer[index]){
            case 'A':
                index++;
                if(!getCoordinate(&d, 5, 5)) return false;
                offsetA = d;
                break;

            case 'B':
                index++;
                if(!getCoordinate(&d, 5, 5)) return false;
                offsetB = d;
                break;

            case '*':
                index++;
                if(offsetA != 0.0 || offsetB != 0.0){
                    printf("Line %d - Warning: Offsets ignored\n", lineNumber);
                }
                return true;

            default:
                printf(
                    "Line %d - Error: Unrecognised Offset Modifier: %c\n",
                    lineNumber,
                    buffer[index]
                );
                return false;
        }
        whiteSpace();
    }

    return false;
}
//------------------------------------------------------------------------------

bool Gerber::plotFilm(){
    printf("Line %d - Error: PlotFilm not implemented\n", lineNumber);

    startOfLevel = false;

    while(index < length){
        if(buffer[index] == '%') return true;
        index++;
    }

    return false;
}
//------------------------------------------------------------------------------

bool Gerber::scaleFactor(){
    double d;

    startOfLevel = false;

    whiteSpace();

    while(index < length){
        switch(buffer[index]){
            case 'A':
                index++;
                if(!getFloat(&d)) return false;
                scaleA = d;
                break;

            case 'B':
                index++;
                if(!getFloat(&d)) return false;
                scaleB = d;
                break;

            case '*':
                index++;
                if(scaleB != 1.0 || scaleB != 1.0){
                    printf("Line %d - Warning: Scale Factor ignored\n", lineNumber);
                }
                return true;

            default:
                printf(
                    "Line %d - Error: Unrecognised Scale Factor Modifier: %c\n",
                    lineNumber,
                    buffer[index]
                );
                return false;
        }
        whiteSpace();
    }

    return false;
}
//------------------------------------------------------------------------------

bool Gerber::stepAndRepeat(){
    int            x, y;
    double         i, j;
    Level* level;

    if(!startOfLevel){
        level = new Level(currentLevel, units);
        add(level);
    }
    startOfLevel = true;

    x = y = 1;
    i = j = 0.0;

    whiteSpace();

    while(index < length){
        switch(buffer[index]){
            case 'X':
                index++;
                if(!getInteger(&x)) return false;
                break;

            case 'Y':
                index++;
                if(!getInteger(&y)) return false;
                break;

            case 'I':
                index++;
                if(!getFloat(&i)) return false;
                break;

            case 'J':
                index++;
                if(!getFloat(&j)) return false;
                break;

            case '*':
                index++;
                currentLevel->countX = x;
                currentLevel->countY = y;
                currentLevel->stepX  = get_mm(i);
                currentLevel->stepY  = get_mm(j);
                return true;

            default:
                printf(
                    "Line %d - Error: Unrecognised Step-and-Repeat Modifier: %c\n",
                    lineNumber,
                    buffer[index]
                );
                return false;
        }
        whiteSpace();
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

    whiteSpace();

    while(index < length-1){
        if(buffer[index] == 'A' && buffer[index+1] == 'D'){
            index += 2;
            if(!apertureDefinition()) return false;

        }else if(buffer[index] == 'A' && buffer[index+1] == 'M'){
            index += 2;
            if(!apertureMacro()) return false;

        }else if(buffer[index] == 'A' && buffer[index+1] == 'S'){
            if(warnings){
                printf("Line %d - Warning: Deprecated command: AS\n", lineNumber);
            }
            index += 2;
            if(!axisSelect()) return false;

        }else if(buffer[index] == 'F' && buffer[index+1] == 'S'){
            index += 2;
            if(!formatStatement()) return false;

        }else if(buffer[index] == 'I' && buffer[index+1] == 'C'){
            index += 2;
            if(!ic()) return false;

        }else if(buffer[index] == 'I' && buffer[index+1] == 'F'){
            index += 2;
            if(!includeFile()) return false;

        }else if(buffer[index] == 'I' && buffer[index+1] == 'J'){
            index += 2;
            if(!imageJustify()) return false;

        }else if(buffer[index] == 'I' && buffer[index+1] == 'N'){
            if(warnings){
                printf("Line %d - Warning: Deprecated command: IN\n", lineNumber);
            }
            index += 2;
            if(!imageName()) return false;

        }else if(buffer[index] == 'I' && buffer[index+1] == 'O'){
            index += 2;
            if(!imageOffset()) return false;

        }else if(buffer[index] == 'I' && buffer[index+1] == 'P'){
            if(warnings){
                printf("Line %d - Warning: Deprecated command: IP\n", lineNumber);
            }
            index += 2;
            if(!imagePolarity()) return false;

        }else if(buffer[index] == 'I' && buffer[index+1] == 'R'){
            if(warnings){
                printf("Line %d - Warning: Deprecated command: IR\n", lineNumber);
            }
            index += 2;
            if(!imageRotation()) return false;

        }else if(buffer[index] == 'K' && buffer[index+1] == 'O'){
            index += 2;
            if(!knockout()) return false;

        }else if(buffer[index] == 'L' && buffer[index+1] == 'N'){
            if(warnings){
                printf("Line %d - Warning: Deprecated command: LN\n", lineNumber);
            }
            index += 2;
            if(!levelName()) return false;

        }else if(buffer[index] == 'L' && buffer[index+1] == 'P'){
            index += 2;
            if(!levelPolarity()) return false;

        }else if(buffer[index] == 'M' && buffer[index+1] == 'I'){
            if(warnings){
                printf("Line %d - Warning: Deprecated command: MI\n", lineNumber);
            }
            index += 2;
            if(!mirrorImage()) return false;

        }else if(buffer[index] == 'M' && buffer[index+1] == 'O'){
            index += 2;
            if(!mode()) return false;

        }else if(buffer[index] == 'O' && buffer[index+1] == 'F'){
            if(warnings){
                printf("Line %d - Warning: Deprecated command: OF\n", lineNumber);
            }
            index += 2;
            if(!offset()) return false;

        }else if(buffer[index] == 'P' && buffer[index+1] == 'F'){
            index += 2;
            if(!plotFilm()) return false;

        }else if(buffer[index] == 'S' && buffer[index+1] == 'F'){
            if(warnings){
                printf("Line %d - Warning: Deprecated command: SF\n", lineNumber);
            }
            index += 2;
            if(!scaleFactor()) return false;

        }else if(buffer[index] == 'S' && buffer[index+1] == 'R'){
            index += 2;
            if(!stepAndRepeat()) return false;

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
                lineNumber,
                buffer[index],
                buffer[index+1]
            );
            return false;
        }
        whiteSpace();
    }

    printf("Line %d - Error: Parameter Block without end-delimiter\n", lineNumber);

    index = i;
    return false;
}
//------------------------------------------------------------------------------

void Gerber::setBBox(){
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

        if(temp->countX > 1){
            r = l + temp->stepX*(temp->countX-1) + w;
        }

        if(temp->countY > 1){
            t = b + temp->stepY*(temp->countY-1) + h;
        }

        if(left   > l) left   = l;
        if(bottom > b) bottom = b;
        if(right  < r) right  = r;
        if(top    < t) top    = t;

        temp = temp->next;
    }
}
//------------------------------------------------------------------------------

bool Gerber::getGerber(){
    bool   endOfFile;
    double d;

    whiteSpace();

    while(index < length){
        switch(buffer[index]){
            case 'N':
                index++;
                if(!nCode()) return false;
                break;

            case 'G':
                index++;
                if(!gCode()) return false;
                break;

            case 'D':
                index++;
                if(!dCode()) return false;
                break;

            case 'M':
                index++;
                if(!mCode(&endOfFile)) return false;
                if(endOfFile){
                    setBBox();
                    return true;
                }
                break;

            case 'X':
                index++;
                if(!getCoordinate(&d, format.xInteger, format.xDecimal)) return false;
                if(!currentLevel) add(new Level(0, units));
                currentLevel->X = d;
                break;

            case 'Y':
                index++;
                if(!getCoordinate(&d, format.yInteger, format.yDecimal)) return false;
                if(!currentLevel) add(new Level(0, units));
                currentLevel->Y = d;
                break;

            case 'I':
                index++;
                if(!getCoordinate(&d, format.xInteger, format.xDecimal)) return false;
                if(!currentLevel) add(new Level(0, units));
                currentLevel->I = d;
                break;

            case 'J':
                index++;
                if(!getCoordinate(&d, format.yInteger, format.yDecimal)) return false;
                if(!currentLevel) add(new Level(0, units));
                currentLevel->J = d;
                break;

            case '*':
                index++;
                if(currentLevel) currentLevel->run(lineNumber);
                break;

            case '\n':
                lineNumber++;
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
        whiteSpace();
    }

    printf("Line %d - Error: No end-of-file code\n", lineNumber);
    return false;
}
//------------------------------------------------------------------------------

void Gerber::clear(){
    cleanup   ();
    initialise();
}
//------------------------------------------------------------------------------

bool Gerber::loadGerber(const char* fileName){
    bool b;

    startOfLevel = false;

    if(file.open(fileName, FileWrapper::Access::Read)){
        length     = file.getSize();
        buffer     = new char[length];
        index      = 0;
        lineNumber = 1;
        file.read(buffer, length);
        file.close();
        b = getGerber();
        delete[] buffer;
        return b;

    }else{
        error("%s", getErrorString(GetLastError()));
    }

    return false;
}
//------------------------------------------------------------------------------
