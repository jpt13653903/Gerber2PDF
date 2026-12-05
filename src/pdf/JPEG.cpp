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

#include "JPEG.h"
using namespace pdf;
//------------------------------------------------------------------------------

JPEG::JPEG(const char* name) : Image(name){
    JPEG::filter.set("DCTDecode");

    update();
}
//------------------------------------------------------------------------------

void JPEG::update(){
    dictionary.clear();
    dictionary.addEntry("Type"            , &type);
    dictionary.addEntry("Subtype"         , &subtype);
    dictionary.addEntry("Name"            , &name);
    dictionary.addEntry("Width"           , &width);
    dictionary.addEntry("Height"          , &height);
    dictionary.addEntry("ColorSpace"      , &colourSpace);
    dictionary.addEntry("BitsPerComponent", &bitsPerColour);
    dictionary.addEntry("Interpolate"     , &interpolate);
    dictionary.addEntry("Length"          , &length);
    dictionary.addEntry("Filter"          , &filter);
}
//------------------------------------------------------------------------------

void JPEG::getSizes(const unsigned char* buffer, unsigned length){
    int      sectionLength;
    int      marker;
    int      tasks = 0;
    unsigned index = 0;

    int units    = 0;
    int xDensity = 0;
    int yDensity = 0;

    int precision = 0;
    int width     = 0;
    int height    = 0;

    while(index < length-4 && tasks < 3){
        if(buffer[index++] != 0xFF) return;
        marker = buffer[index++];
        sectionLength = (buffer[index  ] << 8) +
                         buffer[index+1];
        switch(marker){
            case 0xD8: // Start of image
                tasks++;
                break;

            case 0xE0: // Application Segment
                if(buffer[index+2] == 'J' &&
                      buffer[index+3] == 'F' &&
                      buffer[index+4] == 'I' &&
                      buffer[index+5] == 'F' &&
                      buffer[index+6] == 0   ){
                    units    =  buffer[index+ 9];
                    xDensity = (buffer[index+10] << 8) |
                                buffer[index+11];
                    yDensity = (buffer[index+12] << 8) |
                                buffer[index+13];
                    tasks++;
                }
                index += sectionLength;
                break;

            case 0xC0:
            case 0xC1:
            case 0xC2:
            case 0xC3:
            case 0xC9:
            case 0xCA:
            case 0xCB:
                precision =  buffer[index+2];
                height    = (buffer[index+3] << 8) |
                             buffer[index+4];
                width     = (buffer[index+5] << 8) |
                             buffer[index+6];
                index += sectionLength;
                tasks ++;
                break;

            default:
                index += sectionLength;
                break;
        }
    }

    switch(units){
        case 2: // cm
            width_mm  = (double)width  / (double)xDensity * 10.0;
            height_mm = (double)height / (double)yDensity * 10.0;
            break;
        case 0: // None
        case 1: // Inches
        default:
            width_mm  = (double)width  / (double)xDensity * 25.4;
            height_mm = (double)height / (double)yDensity * 25.4;
            break;
    }

    bitsPerColour   = precision;
    JPEG::width  = width;
    JPEG::height = height;
}
//------------------------------------------------------------------------------

bool JPEG::loadFromFile(const char* filename){
    int   length;
    char* buffer;
    FileWrapper file;

    if(file.open(filename, FileWrapper::Access::Read)){
        length = file.getSize();
        buffer = new char[length];
        file.read(buffer, length);
        addBinary((unsigned char*)buffer, length);
        getSizes ((unsigned char*)buffer, length);
        file.close();
        delete[] buffer;
        return true;

    }else{
        error("%s", getErrorString(GetLastError()));
    }

    return false;
}
//------------------------------------------------------------------------------`
