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

#include "pdf/JPEG.h"
using namespace pdf;
//------------------------------------------------------------------------------

#include "toolbox/FileWrapper.h"
#include "toolbox/FancyPrint.h"
//------------------------------------------------------------------------------

JPEG::JPEG(const char* name) : Image(name){
    JPEG::filter.set("DCTDecode");

    update();
}
//------------------------------------------------------------------------------

void JPEG::update(){
    dictionary.clear();
    dictionary.add_entry("Type"            , &type);
    dictionary.add_entry("Subtype"         , &subtype);
    dictionary.add_entry("Name"            , &name);
    dictionary.add_entry("Width"           , &width);
    dictionary.add_entry("Height"          , &height);
    dictionary.add_entry("ColorSpace"      , &colour_space);
    dictionary.add_entry("BitsPerComponent", &bits_per_colour);
    dictionary.add_entry("Interpolate"     , &interpolate);
    dictionary.add_entry("Length"          , &length);
    dictionary.add_entry("Filter"          , &filter);
}
//------------------------------------------------------------------------------

void JPEG::get_sizes(const unsigned char* buffer, unsigned length){
    int      section_length;
    int      marker;
    int      tasks = 0;
    unsigned index = 0;

    int units     = 0;
    int x_density = 0;
    int y_density = 0;

    int precision = 0;
    int width     = 0;
    int height    = 0;

    while(index < length-4 && tasks < 3){
        if(buffer[index++] != 0xFF) return;
        marker = buffer[index++];
        section_length = (buffer[index  ] << 8) +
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
                    units     =  buffer[index+ 9];
                    x_density = (buffer[index+10] << 8) |
                                buffer[index+11];
                    y_density = (buffer[index+12] << 8) |
                                buffer[index+13];
                    tasks++;
                }
                index += section_length;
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
                index += section_length;
                tasks ++;
                break;

            default:
                index += section_length;
                break;
        }
    }

    switch(units){
        case 2: // cm
            width_mm  = (double)width  / (double)x_density * 10.0;
            height_mm = (double)height / (double)y_density * 10.0;
            break;
        case 0: // None
        case 1: // Inches
        default:
            width_mm  = (double)width  / (double)x_density * 25.4;
            height_mm = (double)height / (double)y_density * 25.4;
            break;
    }

    bits_per_colour   = precision;
    JPEG::width  = width;
    JPEG::height = height;
}
//------------------------------------------------------------------------------

bool JPEG::load_from_file(const char* filename){
    int   length;
    char* buffer;
    toolbox::FileWrapper file;

    if(file.open(filename, toolbox::FileWrapper::Access::Read)){
        length = file.get_size();
        buffer = new char[length];
        file.read(buffer, length);
        add_binary((unsigned char*)buffer, length);
        get_sizes ((unsigned char*)buffer, length);
        file.close();
        delete[] buffer;
        return true;

    }else{
        error("%s", toolbox::get_error_string(GetLastError()));
    }

    return false;
}
//------------------------------------------------------------------------------`
