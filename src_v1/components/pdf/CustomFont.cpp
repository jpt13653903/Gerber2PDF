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

#include "pdf/CustomFont.h"
using namespace pdf;
//------------------------------------------------------------------------------

CustomFont::CustomFont(const char* name) : Font(name){
    widths.object = &widths_array;

    dictionary.clear();
    dictionary.add_entry("Type"          , &type);
    dictionary.add_entry("Subtype"       , &subtype);
    dictionary.add_entry("Widths"        , &widths);
    dictionary.add_entry("LastChar"      , &last_char);
    dictionary.add_entry("BaseFont"      , &base_font);
    dictionary.add_entry("FirstChar"     , &first_char);
    dictionary.add_entry("FontDescriptor", &font_descriptor);

    the_widths = 0;
}
//------------------------------------------------------------------------------

CustomFont::~CustomFont(){
    if(the_widths) delete[] the_widths;
}
//------------------------------------------------------------------------------

void CustomFont::set_widths(){
    int j;
    int first_char = 0;
    int last_char  = 0;

    first_char = 0;
    while(first_char < 0x100 && !metrics.has_glyph(first_char)){
        first_char++;
    }

    last_char = 0xFF;
    while(last_char >= 0 && !metrics.has_glyph(last_char)){
        last_char--;
    }
    if(last_char < 0) last_char = 0;

    if(first_char > last_char) first_char = last_char;
    CustomFont::first_char = first_char;
    CustomFont::last_char  = last_char;

    if(the_widths) delete[] the_widths;
    the_widths = new Number[last_char - first_char + 1];

    for(j = first_char; j <= last_char; j++){
        the_widths[j-first_char] = metrics.advance(j);
        widths_array.add(&(the_widths[j-first_char]));
    }
}
//------------------------------------------------------------------------------

void CustomFont::load_font(const char* file_name){
    int   j;
    char* buffer;

    for(j = 0; file_name[j]; j++);
    buffer = new char[j+5];

    for(j = 0; file_name[j]; j++){
        buffer[j] = file_name[j];
    }
    buffer[j++] = '.';
    buffer[j++] = 'a';
    buffer[j++] = 'f';
    buffer[j++] = 'm';
    buffer[j  ] = 0;

    if(metrics.load_afm(buffer)){
        buffer[j-3] = 'p';
        buffer[j-2] = 'f';
        buffer[j-1] = 'b';
        font_descriptor.font_file.load_pfb( buffer );
        font_descriptor.load_metrics     (&metrics);
        base_font.set(metrics.font_name);
        set_widths();
    }

    font_descriptor.font_file.deflate();

    delete[] buffer;
}
//------------------------------------------------------------------------------
