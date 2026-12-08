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

#include "pdf/Type3Font.h"
using namespace pdf;
//------------------------------------------------------------------------------

Type3Font::Type3Font(const char* name, bool use_cmyk) : Font(name){
    this->use_cmyk = use_cmyk;

    widths   .object = &widths_array;
    encoding .object = &encoding_dictionary;
    char_procs.object = &char_procs_dictionary;

    left   = 0;
    bottom = 0;
    right  = 0;
    top    = 0;
    font_bbox.add(&left);
    font_bbox.add(&bottom);
    font_bbox.add(&right);
    font_bbox.add(&top);

    thousandth = 0.001;
    zero       = 0.000;
    font_matrix.add(&thousandth);
    font_matrix.add(&zero);
    font_matrix.add(&zero);
    font_matrix.add(&thousandth);
    font_matrix.add(&zero);
    font_matrix.add(&zero);

    subtype.set("Type3");

    resources.one_line = true;

    encoding_type.set("Encoding");
    encoding_dictionary.add_entry("Type", &encoding_type);
    encoding_dictionary.add_entry("Differences", &differences);

    the_widths       = 0;
    differences_code = 0;
    differences_name = 0;

    update();
}
//------------------------------------------------------------------------------

Type3Font::~Type3Font(){
    if(the_widths      ) delete[] the_widths;
    if(differences_code) delete[] differences_code;
    if(differences_name) delete[] differences_name;
}
//------------------------------------------------------------------------------

void Type3Font::update(){
    dictionary.clear();

                              dictionary.add_entry("Type"       , &type       );
                              dictionary.add_entry("Subtype"    , &subtype    );
                              dictionary.add_entry("Widths"     , &widths     );
                              dictionary.add_entry("FontBBox"   , &font_bbox  );
                              dictionary.add_entry("Encoding"   , &encoding   );
                              dictionary.add_entry("LastChar"   , &last_char  );
                              dictionary.add_entry("CharProcs"  , &char_procs );
                              dictionary.add_entry("FirstChar"  , &first_char );
    if(resources.get_count()){ dictionary.add_entry("Resources" , &resources  ); }
                              dictionary.add_entry("FontMatrix", &font_matrix);
}
//------------------------------------------------------------------------------

void Type3Font::set_widths(){
    int j, first, last;

    for(first = 0   ; first < 0x100 && !metrics.has_glyph(first); first++);
    for(last  = 0xFF; last  >     0 && !metrics.has_glyph(last ); last--);

    if(first > last) first = last;
    first_char = first;
    last_char  = last;

    if(the_widths) delete[] the_widths;
    the_widths = new Number[last-first+1];

    widths_array.clear();
    for(j = 0; j <= last-first; j++){
        the_widths[j] = metrics.advance(first+j);
        widths_array.add(the_widths+j);
    }
}
//------------------------------------------------------------------------------

void Type3Font::set_encoding(){
    int  j, q, N, first;
    char string[0x100]; // Assume a name is never longer than 0x100 characters

    differences.clear();
    if(differences_code) delete[] differences_code;
    if(differences_name) delete[] differences_name;

    first = first_char.value;

    N = last_char.value - first + 1;

    // Wastes memory, but little enough
    differences_code = new Number[N];
    differences_name = new Name  [N];

    q = 0;
    differences_code[q] = first;
    differences.add(differences_code);
    q++;
    for(j = 0; j < N; j++){
        if(metrics.has_glyph(first+j)){
            metrics.name(first+j, string);
            differences_name[j].set(string);
            differences.add(differences_name+j);

        }else{
            j++;
            while(j < N && !metrics.has_glyph(first+j)) j++;
            if(j < N){
                differences_code[q] = first+j;
                differences.add(differences_code+q);
                q++;
                j--; // So the loop can add one and still be correct
            }
        }
    }
}
//------------------------------------------------------------------------------

Contents* Type3Font::new_glyph(
    const char* name,
    double      left,
    double      bottom,
    double      right,
    double      top,
    double      advance
){
    int       l;
    char*     buffer;
    Number na, nb, nc, nd, ne, nf;

    Contents* contents = new Contents(use_cmyk);

    metrics.add_metric(name, left, bottom, right, top, advance);

    Type3Font::left   = metrics.box.left;
    Type3Font::bottom = metrics.box.bottom;
    Type3Font::right  = metrics.box.right;
    Type3Font::top    = metrics.box.top;

    char_procs_dictionary.add_entry(name, contents);

    // Add "w_x w_y ll_x ll_y ur_x ur_y d1"
    na = advance;
    nb = 0;
    nc = left;
    nd = bottom;
    ne = right;
    nf = top;

    l = na.get_length() + 1 +
        nb.get_length() + 1 +
        nc.get_length() + 1 +
        nd.get_length() + 1 +
        ne.get_length() + 1 +
        nf.get_length();
    buffer = new char[l+4];

    l  = na.get_output(buffer);
    buffer[l++] = ' ';
    l += nb.get_output(buffer+l);
    buffer[l++] = ' ';
    l += nc.get_output(buffer+l);
    buffer[l++] = ' ';
    l += nd.get_output(buffer+l);
    buffer[l++] = ' ';
    l += ne.get_output(buffer+l);
    buffer[l++] = ' ';
    l += nf.get_output(buffer+l);

    buffer[l++] = ' ';
    buffer[l++] = 'd';
    buffer[l++] = '1';
    buffer[l++] = 0;

    contents->add_line(buffer);

    delete[] buffer;

    return contents;
}
//------------------------------------------------------------------------------

int Type3Font::compare(const char* s1, const char* s2){
    int j;

    for(j = 0; s1[j] && s2[j]; j++){
        if(s1[j] < s2[j]) return -1;
        if(s1[j] > s2[j]) return  1;
    }

    if(s1[j]) return  1;
    if(s2[j]) return -1;

    return 0;
}
//------------------------------------------------------------------------------

Contents* Type3Font::get_glyph(){
    char    key [0x100];
    char    name[0x100];
    double  d, x, y;
    double  c1x, c1y, c2x, c2y;
    double  w, h, r, rx, ry, a;

    parser.get_name     (name);
    parser.get_end_of_line();

    Contents* glyph = new_glyph(
        name,
        metrics.left   (metrics.code(name)),
        metrics.bottom (metrics.code(name)),
        metrics.right  (metrics.code(name)),
        metrics.top    (metrics.code(name)),
        metrics.advance(metrics.code(name))
    );

    while(parser.get_key(key)){
        if(!compare(key, "EndGlyph")){
            glyph->deflate();
            return glyph;

        }else if(!compare(key, "CS")){ // Cap Style
            parser.get_number(&d);
            glyph->line_cap((Contents::CapStyle)((int)d));

        }else if(!compare(key, "JS")){ // Join Style
            parser.get_number(&d);
            glyph->line_join((Contents::JoinStyle)((int)d));

        }else if(!compare(key, "LW")){ // Line width
            parser.get_number(&d);
            glyph->line_width(d);

        }else if(!compare(key, "Rect")){ // Rectangle
            parser.get_number(&x);
            parser.get_number(&y);
            parser.get_number(&w);
            parser.get_number(&h);
            glyph->rectangle(x, y, w, h);

        }else if(!compare(key, "Circ")){ // Circle
            parser.get_number(&x);
            parser.get_number(&y);
            parser.get_number(&r);
            glyph->circle(x, y, r);

        }else if(!compare(key, "Ellipse")){ // Ellipse
            parser.get_number(& x);
            parser.get_number(& y);
            parser.get_number(&rx);
            parser.get_number(&ry);
            glyph->ellipse(x, y, rx, ry);

        }else if(!compare(key, "BL")){ // Begin Line
            parser.get_number(&x);
            parser.get_number(&y);
            glyph->begin_line(x, y);

        }else if(!compare(key, "L")){ // Line
            parser.get_number(&x);
            parser.get_number(&y);
            glyph->line(x, y);

        }else if(!compare(key, "A")){ // Arc
            parser.get_number(&x);
            parser.get_number(&y);
            parser.get_number(&a);
            glyph->arc(x, y, a);

        }else if(!compare(key, "B")){ // Cubic Bezier
            parser.get_number(&c1x);
            parser.get_number(&c1y);
            parser.get_number(&c2x);
            parser.get_number(&c2y);
            parser.get_number(&  x);
            parser.get_number(&  y);
            glyph->bezier(c1x, c1y, c2x, c2y, x, y);

        }else if(!compare(key, "C")){ // Close
            glyph->close();

        }else if(!compare(key, "S")){ // Stroke
            glyph->stroke();

        }else if(!compare(key, "F")){ // Fill
            glyph->fill();

        }else if(!compare(key, "FS")){ // Fill and Stroke
            glyph->fill_stroke();

        }else{ // Ignore others
            printf("Warning: Unknown path operator %s\n", key);
            if(!parser.ignore(key)) return 0;
        }
    }

    return 0;
}
//------------------------------------------------------------------------------

Contents** Type3Font::get_glyphs(unsigned* glyph_count){
    int  count;
    char key[0x100];

    *glyph_count = 0;

    parser.get_white_space();
    parser.get_integer     (&count);
    parser.get_end_of_line ();

    Contents** glyphs = new Contents*[count];

    while(parser.get_key(key)){
        if(!compare(key, "EndFontGlyphs")){
            if((int)(*glyph_count) < count-1) printf("Error: Too few glyph declarations");
            return glyphs;

        }else if(!compare(key, "StartGlyph")){
            if((int)(*glyph_count) < count){
                glyphs[(*glyph_count)++] = get_glyph();
            }else{
                printf("Error: Too many glyph declarations\n");
                parser.get_end_of_line();
            }

        }else{ // Ignore others
            if(!parser.ignore(key)) return 0;
        }
    }

    printf("Error: \"EndFontGlyphs\" expected\n");
    *glyph_count = 0;
    return 0;
}
//------------------------------------------------------------------------------

Contents** Type3Font::get_font_glyphs(unsigned* glyph_count){
    char string[0x1000];

    while(parser.get_key(string)){
        if(!compare(string, "StartFontGlyphs")){
            return get_glyphs(glyph_count);

        }else{ // Ignore others
            printf("Warning: No glyphs to load\n");
            if(!parser.ignore(string)) return 0;
        }
    }

    return 0;
}
//------------------------------------------------------------------------------

Contents** Type3Font::load_t3f(const char* file_name, unsigned* glyph_count){
    Contents** glyphs;

    *glyph_count = 0;

    if(parser.open(file_name)){
        if(!metrics.load_afm(&parser)) return 0;
        parser.get_end_of_line();
        glyphs = get_font_glyphs(glyph_count);
        parser.close();
        return glyphs;
    }

    return 0;
}
//------------------------------------------------------------------------------
