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

#include "pdf/PNG.h"
using namespace pdf;
//------------------------------------------------------------------------------

#include "toolbox/FileWrapper.h"
#include "toolbox/FancyPrint.h"
//------------------------------------------------------------------------------

PNG::PNG(const char* name) : Image(name){
    PNG::filter.set("FlateDecode");

    predictor = 10;
    colours   = 3;

    decode_parms.indent = 1;

    interpolate_image = false;

    update();
}
//------------------------------------------------------------------------------

void PNG::update(){
    dictionary.clear();
    dictionary.add_entry("Type"            , &type);
    dictionary.add_entry("Subtype"         , &subtype);
    dictionary.add_entry("Name"            , &name);
    dictionary.add_entry("Width"           , &width);
    dictionary.add_entry("Height"          , &height);
    dictionary.add_entry("ColorSpace"      , &colour_space);
    dictionary.add_entry("BitsPerComponent", &bits_per_colour);

    if(interpolate_image) dictionary.add_entry("Interpolate", &interpolate);

    dictionary.add_entry("Length"          , &length);
    dictionary.add_entry("Filter"          , &filter);
    dictionary.add_entry("DecodeParms"     , &decode_parms);

    decode_parms.clear();
    decode_parms.add_entry("Colors"          , &colours);
    decode_parms.add_entry("Columns"         , &width);
    decode_parms.add_entry("Predictor"       , &predictor);
    decode_parms.add_entry("BitsPerComponent", &bits_per_colour);
}
//------------------------------------------------------------------------------

void PNG::set_interpolate(bool interpolate){
    interpolate_image = interpolate;
    update();
}
//------------------------------------------------------------------------------

static bool equal(const char* s1, const char* s2){
    int j;
    for(j = 0; s1[j] && s2[j]; j++){
        if(s1[j] != s2[j]) return false;
    }
    if(s1[j] != s2[j]) return false;
    return true;
}
//------------------------------------------------------------------------------

void PNG::remove_alpha(){
    int x, y, j, q;
    int w = width .value;
    int h = height.value;

    j = q = 0;
    for(y = 0; y < h; y++){
        for(x = 0; x < w; x++){
            if(x == 0) buffer[q++] = buffer[j++]; // Filter
            buffer[q++] = buffer[j++]; // Red
            buffer[q++] = buffer[j++]; // Green
            buffer[q++] = buffer[j++]; // Blue
            j++; // Alpha
        }
    }

    length = q;
}
//------------------------------------------------------------------------------

void PNG::decode(const unsigned char* buffer, unsigned length){
    char     marker[5] = {0, 0, 0, 0, 0};
    unsigned index = 0;
    unsigned section_length;

    int  bit_depth   = 0;
    int  width       = 0;
    int  height      = 0;
    int  colour_type = 0;

    #define PaletteUsed (colour_type & 0x1)
    #define ColourUsed  (colour_type & 0x2)
    #define AlphaUsed   (colour_type & 0x4)

    int units     = 0;
    int x_density = 300;
    int y_density = 300;

    // Header 0x: 89 50 4E 47 0D 0A 1A 0A
    if(buffer[index++] != 137) return;
    if(buffer[index++] != 'P') return;
    if(buffer[index++] != 'N') return;
    if(buffer[index++] != 'G') return;
    if(buffer[index++] !=  13) return;
    if(buffer[index++] !=  10) return;
    if(buffer[index++] !=  26) return;
    if(buffer[index++] !=  10) return;

    while(index < length-8){
        section_length = (buffer[index  ] << 24) |
                        (buffer[index+1] << 16) |
                        (buffer[index+2] <<  8) |
                         buffer[index+3]; index += 4;
        marker[0]     =  buffer[index++];
        marker[1]     =  buffer[index++];
        marker[2]     =  buffer[index++];
        marker[3]     =  buffer[index++];

        if(equal(marker, "IHDR")){
            width      = (buffer[index  ] << 24) |
                         (buffer[index+1] << 16) |
                         (buffer[index+2] <<  8) |
                          buffer[index+3]; index += 4;
            height     = (buffer[index  ] << 24) |
                         (buffer[index+1] << 16) |
                         (buffer[index+2] <<  8) |
                          buffer[index+3]; index += 4;
            bit_depth   =  buffer[index++];
            colour_type =  buffer[index++];
            index++; // Compression Method
            index++; // Filter Method
            index++; // Interlace Method

        }else if(equal(marker, "pHYs")){
            x_density = (buffer[index  ] << 24) |
                       (buffer[index+1] << 16) |
                       (buffer[index+2] <<  8) |
                        buffer[index+3]; index += 4;
            y_density = (buffer[index  ] << 24) |
                       (buffer[index+1] << 16) |
                       (buffer[index+2] <<  8) |
                        buffer[index+3]; index += 4;
            units    =  buffer[index++];

        }else if(equal(marker, "IDAT")){
            add_binary(buffer+index, section_length);
            index += section_length;

        }else if(equal(marker, "IEND")){
            break;

        }else{
            index += section_length;
        }
        index += 4; // The CRC
    }

    switch(units){
        case 1: // Meters
            width_mm  = (double)width  / (double)x_density * 1000.0;
            height_mm = (double)height / (double)y_density * 1000.0;
            break;
        case 0: // None
        default:
            width_mm  = (double)width  / (double)x_density * 25.4;
            height_mm = (double)height / (double)y_density * 25.4;
            break;
    }

    bits_per_colour  = bit_depth;
    PNG::width  = width;
    PNG::height = height;

    if(ColourUsed) colours = 3;
    if(AlphaUsed){
        inflate();
        remove_alpha();
        Deflate();
    }
}
//------------------------------------------------------------------------------

bool PNG::load_from_file(const char* filename){
    int   length;
    char* buffer;
    toolbox::FileWrapper file;

    if(file.open(filename, toolbox::FileWrapper::Access::Read)){
        length = file.get_size();
        buffer = new char[length];
        file.read(buffer, length);
        decode((unsigned char*)buffer, length);
        file.close();
        delete[] buffer;
        return true;

    }else{
        error("%s", toolbox::get_error_string(GetLastError()));
    }

    return false;
}
//------------------------------------------------------------------------------`
