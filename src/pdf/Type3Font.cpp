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

#include "Type3Font.h"
using namespace pdf;
//------------------------------------------------------------------------------

Type3Font::Type3Font(const char* name, bool useCMYK) : Font(name){
    this->useCMYK = useCMYK;

    widths   .object = &widthsArray;
    encoding .object = &encodingDictionary;
    charProcs.object = &charProcsDictionary;

    left   = 0;
    bottom = 0;
    right  = 0;
    top    = 0;
    fontBBox.add(&left);
    fontBBox.add(&bottom);
    fontBBox.add(&right);
    fontBBox.add(&top);

    thousandth = 0.001;
    zero       = 0.000;
    fontMatrix.add(&thousandth);
    fontMatrix.add(&zero);
    fontMatrix.add(&zero);
    fontMatrix.add(&thousandth);
    fontMatrix.add(&zero);
    fontMatrix.add(&zero);

    subtype.set("Type3");

    resources.oneLine = true;

    encodingType.set("Encoding");
    encodingDictionary.addEntry("Type", &encodingType);
    encodingDictionary.addEntry("Differences", &differences);

    theWidths       = 0;
    differencesCode = 0;
    differencesName = 0;

    update();
}
//------------------------------------------------------------------------------

Type3Font::~Type3Font(){
    if(theWidths      ) delete[] theWidths;
    if(differencesCode) delete[] differencesCode;
    if(differencesName) delete[] differencesName;
}
//------------------------------------------------------------------------------

void Type3Font::update(){
    dictionary.clear();

                              dictionary.addEntry("Type"      , &type      );
                              dictionary.addEntry("Subtype"   , &subtype   );
                              dictionary.addEntry("Widths"    , &widths    );
                              dictionary.addEntry("FontBBox"  , &fontBBox  );
                              dictionary.addEntry("Encoding"  , &encoding  );
                              dictionary.addEntry("LastChar"  , &lastChar  );
                              dictionary.addEntry("CharProcs" , &charProcs );
                              dictionary.addEntry("FirstChar" , &firstChar );
    if(resources.getCount()){ dictionary.addEntry("Resources" , &resources ); }
                              dictionary.addEntry("FontMatrix", &fontMatrix);
}
//------------------------------------------------------------------------------

void Type3Font::setWidths(){
    int j, first, last;

    for(first = 0   ; first < 0x100 && !metrics.hasGlyph(first); first++);
    for(last  = 0xFF; last  >     0 && !metrics.hasGlyph(last ); last--);

    if(first > last) first = last;
    firstChar = first;
    lastChar  = last;

    if(theWidths) delete[] theWidths;
    theWidths = new Number[last-first+1];

    widthsArray.clear();
    for(j = 0; j <= last-first; j++){
        theWidths[j] = metrics.advance(first+j);
        widthsArray.add(theWidths+j);
    }
}
//------------------------------------------------------------------------------

void Type3Font::setEncoding(){
    int  j, q, N, first;
    char string[0x100]; // Assume a name is never longer than 0x100 characters

    differences.clear();
    if(differencesCode) delete[] differencesCode;
    if(differencesName) delete[] differencesName;

    first = firstChar.value;

    N = lastChar.value - first + 1;

    // Wastes memory, but little enough
    differencesCode = new Number[N];
    differencesName = new Name  [N];

    q = 0;
    differencesCode[q] = first;
    differences.add(differencesCode);
    q++;
    for(j = 0; j < N; j++){
        if(metrics.hasGlyph(first+j)){
            metrics.name(first+j, string);
            differencesName[j].set(string);
            differences.add(differencesName+j);

        }else{
            j++;
            while(j < N && !metrics.hasGlyph(first+j)) j++;
            if(j < N){
                differencesCode[q] = first+j;
                differences.add(differencesCode+q);
                q++;
                j--; // So the loop can add one and still be correct
            }
        }
    }
}
//------------------------------------------------------------------------------

Contents* Type3Font::newGlyph(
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

    Contents* contents = new Contents(useCMYK);

    metrics.addMetric(name, left, bottom, right, top, advance);

    Type3Font::left   = metrics.box.left;
    Type3Font::bottom = metrics.box.bottom;
    Type3Font::right  = metrics.box.right;
    Type3Font::top    = metrics.box.top;

    charProcsDictionary.addEntry(name, contents);

    // Add "w_x w_y ll_x ll_y ur_x ur_y d1"
    na = advance;
    nb = 0;
    nc = left;
    nd = bottom;
    ne = right;
    nf = top;

    l = na.getLength() + 1 +
        nb.getLength() + 1 +
        nc.getLength() + 1 +
        nd.getLength() + 1 +
        ne.getLength() + 1 +
        nf.getLength();
    buffer = new char[l+4];

    l  = na.getOutput(buffer);
    buffer[l++] = ' ';
    l += nb.getOutput(buffer+l);
    buffer[l++] = ' ';
    l += nc.getOutput(buffer+l);
    buffer[l++] = ' ';
    l += nd.getOutput(buffer+l);
    buffer[l++] = ' ';
    l += ne.getOutput(buffer+l);
    buffer[l++] = ' ';
    l += nf.getOutput(buffer+l);

    buffer[l++] = ' ';
    buffer[l++] = 'd';
    buffer[l++] = '1';
    buffer[l++] = 0;

    contents->addLine(buffer);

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

Contents* Type3Font::getGlyph(){
    char    key [0x100];
    char    name[0x100];
    double  d, x, y;
    double  c1x, c1y, c2x, c2y;
    double  w, h, r, rx, ry, a;

    parser.getName     (name);
    parser.getEndOfLine();

    Contents* glyph = newGlyph(
        name,
        metrics.left   (metrics.code(name)),
        metrics.bottom (metrics.code(name)),
        metrics.right  (metrics.code(name)),
        metrics.top    (metrics.code(name)),
        metrics.advance(metrics.code(name))
    );

    while(parser.getKey(key)){
        if(!compare(key, "EndGlyph")){
            glyph->deflate();
            return glyph;

        }else if(!compare(key, "CS")){ // Cap Style
            parser.getNumber(&d);
            glyph->lineCap((Contents::CapStyle)((int)d));

        }else if(!compare(key, "JS")){ // Join Style
            parser.getNumber(&d);
            glyph->lineJoin((Contents::JoinStyle)((int)d));

        }else if(!compare(key, "LW")){ // Line width
            parser.getNumber(&d);
            glyph->lineWidth(d);

        }else if(!compare(key, "Rect")){ // Rectangle
            parser.getNumber(&x);
            parser.getNumber(&y);
            parser.getNumber(&w);
            parser.getNumber(&h);
            glyph->rectangle(x, y, w, h);

        }else if(!compare(key, "Circ")){ // Circle
            parser.getNumber(&x);
            parser.getNumber(&y);
            parser.getNumber(&r);
            glyph->circle(x, y, r);

        }else if(!compare(key, "Ellipse")){ // Ellipse
            parser.getNumber(& x);
            parser.getNumber(& y);
            parser.getNumber(&rx);
            parser.getNumber(&ry);
            glyph->ellipse(x, y, rx, ry);

        }else if(!compare(key, "BL")){ // Begin Line
            parser.getNumber(&x);
            parser.getNumber(&y);
            glyph->beginLine(x, y);

        }else if(!compare(key, "L")){ // Line
            parser.getNumber(&x);
            parser.getNumber(&y);
            glyph->line(x, y);

        }else if(!compare(key, "A")){ // Arc
            parser.getNumber(&x);
            parser.getNumber(&y);
            parser.getNumber(&a);
            glyph->arc(x, y, a);

        }else if(!compare(key, "B")){ // Cubic Bezier
            parser.getNumber(&c1x);
            parser.getNumber(&c1y);
            parser.getNumber(&c2x);
            parser.getNumber(&c2y);
            parser.getNumber(&  x);
            parser.getNumber(&  y);
            glyph->bezier(c1x, c1y, c2x, c2y, x, y);

        }else if(!compare(key, "C")){ // Close
            glyph->close();

        }else if(!compare(key, "S")){ // Stroke
            glyph->stroke();

        }else if(!compare(key, "F")){ // Fill
            glyph->fill();

        }else if(!compare(key, "FS")){ // Fill and Stroke
            glyph->fillStroke();

        }else{ // Ignore others
            printf("Warning: Unknown path operator %s\n", key);
            if(!parser.ignore(key)) return 0;
        }
    }

    return 0;
}
//------------------------------------------------------------------------------

Contents** Type3Font::getGlyphs(unsigned* glyphCount){
    int  count;
    char key[0x100];

    *glyphCount = 0;

    parser.getWhiteSpace();
    parser.getInteger   (&count);
    parser.getEndOfLine ();

    Contents** glyphs = new Contents*[count];

    while(parser.getKey(key)){
        if(!compare(key, "EndFontGlyphs")){
            if((int)(*glyphCount) < count-1) printf("Error: Too few glyph declarations");
            return glyphs;

        }else if(!compare(key, "StartGlyph")){
            if((int)(*glyphCount) < count){
                glyphs[(*glyphCount)++] = getGlyph();
            }else{
                printf("Error: Too many glyph declarations\n");
                parser.getEndOfLine();
            }

        }else{ // Ignore others
            if(!parser.ignore(key)) return 0;
        }
    }

    printf("Error: \"EndFontGlyphs\" expected\n");
    *glyphCount = 0;
    return 0;
}
//------------------------------------------------------------------------------

Contents** Type3Font::getFontGlyphs(unsigned* glyphCount){
    char string[0x1000];

    while(parser.getKey(string)){
        if(!compare(string, "StartFontGlyphs")){
            return getGlyphs(glyphCount);

        }else{ // Ignore others
            printf("Warning: No glyphs to load\n");
            if(!parser.ignore(string)) return 0;
        }
    }

    return 0;
}
//------------------------------------------------------------------------------

Contents** Type3Font::loadT3F(const char* fileName, unsigned* glyphCount){
    Contents** glyphs;

    *glyphCount = 0;

    if(parser.open(fileName)){
        if(!metrics.loadAFM(&parser)) return 0;
        parser.getEndOfLine();
        glyphs = getFontGlyphs(glyphCount);
        parser.close();
        return glyphs;
    }

    return 0;
}
//------------------------------------------------------------------------------
