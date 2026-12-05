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

#include "CustomFont.h"
using namespace pdf;
//------------------------------------------------------------------------------

CustomFont::CustomFont(const char* name) : Font(name){
    widths.object = &widthsArray;

    dictionary.clear();
    dictionary.addEntry("Type"          , &type);
    dictionary.addEntry("Subtype"       , &subtype);
    dictionary.addEntry("Widths"        , &widths);
    dictionary.addEntry("LastChar"      , &lastChar);
    dictionary.addEntry("BaseFont"      , &baseFont);
    dictionary.addEntry("FirstChar"     , &firstChar);
    dictionary.addEntry("FontDescriptor", &fontDescriptor);

    theWidths = 0;
}
//------------------------------------------------------------------------------

CustomFont::~CustomFont(){
    if(theWidths) delete[] theWidths;
}
//------------------------------------------------------------------------------

void CustomFont::setWidths(){
    int j;
    int firstChar = 0;
    int lastChar  = 0;

    firstChar = 0;
    while(firstChar < 0x100 && !metrics.hasGlyph(firstChar)){
        firstChar++;
    }

    lastChar = 0xFF;
    while(lastChar >= 0 && !metrics.hasGlyph(lastChar)){
        lastChar--;
    }
    if(lastChar < 0) lastChar = 0;

    if(firstChar > lastChar) firstChar = lastChar;
    CustomFont::firstChar = firstChar;
    CustomFont::lastChar  = lastChar;

    if(theWidths) delete[] theWidths;
    theWidths = new Number[lastChar - firstChar + 1];

    for(j = firstChar; j <= lastChar; j++){
        theWidths[j-firstChar] = metrics.advance(j);
        widthsArray.add(&(theWidths[j-firstChar]));
    }
}
//------------------------------------------------------------------------------

void CustomFont::loadFont(const char* fileName){
    int   j;
    char* buffer;

    for(j = 0; fileName[j]; j++);
    buffer = new char[j+5];

    for(j = 0; fileName[j]; j++){
        buffer[j] = fileName[j];
    }
    buffer[j++] = '.';
    buffer[j++] = 'a';
    buffer[j++] = 'f';
    buffer[j++] = 'm';
    buffer[j  ] = 0;

    if(metrics.loadAFM(buffer)){
        buffer[j-3] = 'p';
        buffer[j-2] = 'f';
        buffer[j-1] = 'b';
        fontDescriptor.fontFile.loadPFB( buffer );
        fontDescriptor.loadMetrics     (&metrics);
        baseFont.set(metrics.fontName);
        setWidths();
    }

    fontDescriptor.fontFile.deflate();

    delete[] buffer;
}
//------------------------------------------------------------------------------
