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

#include "PNG.h"
using namespace pdf;
//------------------------------------------------------------------------------

PNG::PNG(const char* name) : Image(name){
    PNG::filter.set("FlateDecode");

    predictor = 10;
    colours   = 3;

    decodeParms.indent = 1;

    interpolateImage = false;

    update();
}
//------------------------------------------------------------------------------

void PNG::update(){
    dictionary.clear();
    dictionary.addEntry("Type"            , &type);
    dictionary.addEntry("Subtype"         , &subtype);
    dictionary.addEntry("Name"            , &name);
    dictionary.addEntry("Width"           , &width);
    dictionary.addEntry("Height"          , &height);
    dictionary.addEntry("ColorSpace"      , &colourSpace);
    dictionary.addEntry("BitsPerComponent", &bitsPerColour);

    if(interpolateImage) dictionary.addEntry("Interpolate", &interpolate);

    dictionary.addEntry("Length"          , &length);
    dictionary.addEntry("Filter"          , &filter);
    dictionary.addEntry("DecodeParms"     , &decodeParms);

    decodeParms.clear();
    decodeParms.addEntry("Colors"          , &colours);
    decodeParms.addEntry("Columns"         , &width);
    decodeParms.addEntry("Predictor"       , &predictor);
    decodeParms.addEntry("BitsPerComponent", &bitsPerColour);
}
//------------------------------------------------------------------------------

void PNG::setInterpolate(bool interpolate){
    interpolateImage = interpolate;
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

void PNG::removeAlpha(){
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
    unsigned sectionLength;

    int  bitDepth   = 0;
    int  width      = 0;
    int  height     = 0;
    int  colourType = 0;

    #define PaletteUsed (colourType & 0x1)
    #define ColourUsed  (colourType & 0x2)
    #define AlphaUsed   (colourType & 0x4)

    int units    = 0;
    int xDensity = 300;
    int yDensity = 300;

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
        sectionLength = (buffer[index  ] << 24) |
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
            bitDepth   =  buffer[index++];
            colourType =  buffer[index++];
            index++; // Compression Method
            index++; // Filter Method
            index++; // Interlace Method

        }else if(equal(marker, "pHYs")){
            xDensity = (buffer[index  ] << 24) |
                       (buffer[index+1] << 16) |
                       (buffer[index+2] <<  8) |
                        buffer[index+3]; index += 4;
            yDensity = (buffer[index  ] << 24) |
                       (buffer[index+1] << 16) |
                       (buffer[index+2] <<  8) |
                        buffer[index+3]; index += 4;
            units    =  buffer[index++];

        }else if(equal(marker, "IDAT")){
            addBinary(buffer+index, sectionLength);
            index += sectionLength;

        }else if(equal(marker, "IEND")){
            break;

        }else{
            index += sectionLength;
        }
        index += 4; // The CRC
    }

    switch(units){
        case 1: // Meters
            width_mm  = (double)width  / (double)xDensity * 1000.0;
            height_mm = (double)height / (double)yDensity * 1000.0;
            break;
        case 0: // None
        default:
            width_mm  = (double)width  / (double)xDensity * 25.4;
            height_mm = (double)height / (double)yDensity * 25.4;
            break;
    }

    bitsPerColour  = bitDepth;
    PNG::width  = width;
    PNG::height = height;

    if(ColourUsed) colours = 3;
    if(AlphaUsed){
        inflate();
        removeAlpha();
        Deflate();
    }
}
//------------------------------------------------------------------------------

bool PNG::loadFromFile(const char* filename){
    int   length;
    char* buffer;
    FileWrapper file;

    if(file.open(filename, FileWrapper::Access::Read)){
        length = file.getSize();
        buffer = new char[length];
        file.read(buffer, length);
        decode((unsigned char*)buffer, length);
        file.close();
        delete[] buffer;
        return true;

    }else{
        error("%s", getErrorString(GetLastError()));
    }

    return false;
}
//------------------------------------------------------------------------------`
