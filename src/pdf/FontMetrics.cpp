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

#include "FontMetrics.h"
using namespace pdf;
//------------------------------------------------------------------------------

static unsigned theGlyphCount;
//------------------------------------------------------------------------------

FontMetrics::FontMetrics(){
    fontName   = 0;
    metrics    = 0;
    characters = 0;

    theGlyphCount = 0;
}
//------------------------------------------------------------------------------

FontMetrics::~FontMetrics(){
    if(fontName  ) delete[] fontName;
    if(metrics   ) delete   metrics;
    if(characters) delete[] characters;
}
//------------------------------------------------------------------------------

FontMetrics::BOX::BOX(){
    left = right = top = bottom = 0;
}
//------------------------------------------------------------------------------

FontMetrics::Kerning::Kerning(){
    name   = 0;
    offset = 0;
    left   = 0;
    right  = 0;
    parent = 0;
    red    = true;
}
//------------------------------------------------------------------------------

FontMetrics::Kerning::~Kerning(){
    if(name ) delete[] name;
    if(left ) delete   left;
    if(right) delete   right;
}
//------------------------------------------------------------------------------

void FontMetrics::restructure(Metric* container, Kerning* N){
    Kerning*  P;  // Parent
    Kerning*  G;  // Grandparent
    Kerning*  U;  // Uncle
    Kerning** gg; // The pointer to the grandparent
    Kerning*  a;  // Leaves
    Kerning*  b;
    Kerning*  c;

    P = N->parent;
    G = P->parent;

    // Find the pointer to the grandparent
    U = G->parent;
    if(U){
        if(G == U->left){
            gg = &(U->left);
        }else{
            gg = &(U->right);
        }
    }else{ // No great grandparent
        gg = &(container->kerning);
    }

    if(P == G->left){
        U = G->right;
    }else{
        U = G->left;
    }

    if(N == P->left){
        if(P == G->left){
            a = N->left;
            b = N->right;
            c = P->right;
            *gg = P;
            P->parent = G->parent;
            P->left   = N;
            P->right  = G;
            N->parent = P;
            N->left   = a;
            N->right  = b;
            G->parent = P;
            G->left   = c;
            G->right  = U;
            if(a) a->parent = N;
            if(b) b->parent = N;
            if(c) c->parent = G;
            P->red = false;
            N->red = true;
            G->red = true;

        }else{ // P is right child of G
            a = N->left;
            b = N->right;
            c = P->right;
            *gg = N;
            N->parent = G->parent;
            N->left   = G;
            N->right  = P;
            P->parent = N;
            P->left   = b;
            P->right  = c;
            G->parent = N;
            G->left   = U;
            G->right  = a;
            if(a) a->parent = G;
            if(b) b->parent = P;
            if(c) c->parent = P;
            N->red = false;
            G->red = true;
            P->red = true;
        }

    }else{ // N is right child of P
        if(P == G->right){
            a = P->left;
            b = N->left;
            c = N->right;
            *gg = P;
            P->parent = G->parent;
            P->left   = G;
            P->right  = N;
            N->parent = P;
            N->left   = b;
            N->right  = c;
            G->parent = P;
            G->left   = U;
            G->right  = a;
            if(a) a->parent = G;
            if(b) b->parent = N;
            if(c) c->parent = N;
            P->red = false;
            G->red = true;
            N->red = true;

        }else{ // P is left child of G
            a = P->left;
            b = N->left;
            c = N->right;
            *gg = N;
            N->parent = G->parent;
            N->left   = P;
            N->right  = G;
            P->parent = N;
            P->left   = a;
            P->right  = b;
            G->parent = N;
            G->left   = c;
            G->right  = U;
            if(a) a->parent = P;
            if(b) b->parent = P;
            if(c) c->parent = G;
            N->red = false;
            P->red = true;
            G->red = true;
        }
    }
}
//------------------------------------------------------------------------------

void FontMetrics::fixDoubleRed(Metric* container, Kerning* N){
    Kerning* P; // Parent
    Kerning* G; // Grandparent
    Kerning* U; // Uncle

    if(N->red){
        P = N->parent;
        if(P){
            if(P->red){
                G = P->parent;
                if(G){
                    if(P == G->left){
                        U = G->right;
                    }else{
                        U = G->left;
                    }
                    if(U && U->red){
                        G->red = true;
                        P->red = false;
                        U->red = false;
                        fixDoubleRed(container, G);
                    }else{
                        restructure(container, N);
                    }
                }else{ // No grandparent
                    P->red = false;
                }
            }
        }else{ // No parent
            N->red = false;
        }
    }
}
//------------------------------------------------------------------------------

bool FontMetrics::insert(Metric* container, Kerning* Node){
    Kerning* temp;

    if(!(container->kerning)){
        Node->red          = false;
        container->kerning = Node;
        return true;
    }

    Node->left  = 0;
    Node->right = 0;
    Node->red   = true; // Insert a red node to maintain black depth

    temp = container->kerning;
    while(temp){
        switch(compare(Node->name, temp->name)){
            case 0: // The entry already exists
                return false;

            case -1:
                if(temp->left){
                    temp = temp->left;
                }else{
                    Node->parent = temp;
                    temp->left = Node;
                    fixDoubleRed(container, Node);
                    return true;
                }
                break;

            case 1:
                if(temp->right){
                    temp = temp->right;
                }else{
                    Node->parent = temp;
                    temp->right  = Node;
                    fixDoubleRed(container, Node);
                    return true;
                }
                break;

            default:
                break;
        }
    }
    return false;
}
//------------------------------------------------------------------------------

FontMetrics::Metric::Metric(){
    code    = -1;
    name    = 0;
    advance = 0;
    kerning = 0;
    left    = 0;
    right   = 0;
    parent  = 0;
    red     = true;
}
//------------------------------------------------------------------------------

FontMetrics::Metric::~Metric(){
    if(name   ) delete[] name;
    if(kerning) delete   kerning;
    if(left   ) delete   left;
    if(right  ) delete   right;

    theGlyphCount--;
}
//------------------------------------------------------------------------------

void FontMetrics::restructure(Metric* N){
    Metric*  P;  // Parent
    Metric*  G;  // Grandparent
    Metric*  U;  // Uncle
    Metric** gg; // The pointer to the grandparent
    Metric*  a;  // Leaves
    Metric*  b;
    Metric*  c;

    P = N->parent;
    G = P->parent;

    // Find the pointer to the grandparent
    U = G->parent;
    if(U){
        if(G == U->left){
            gg = &(U->left);
        }else{
            gg = &(U->right);
        }
    }else{ // No great grandparent
        gg = &metrics;
    }

    if(P == G->left){
        U = G->right;
    }else{
        U = G->left;
    }

    if(N == P->left){
        if(P == G->left){
            a = N->left;
            b = N->right;
            c = P->right;
            *gg = P;
            P->parent = G->parent;
            P->left   = N;
            P->right  = G;
            N->parent = P;
            N->left   = a;
            N->right  = b;
            G->parent = P;
            G->left   = c;
            G->right  = U;
            if(a) a->parent = N;
            if(b) b->parent = N;
            if(c) c->parent = G;
            P->red = false;
            N->red = true;
            G->red = true;

        }else{ // P is right child of G
            a = N->left;
            b = N->right;
            c = P->right;
            *gg = N;
            N->parent = G->parent;
            N->left   = G;
            N->right  = P;
            P->parent = N;
            P->left   = b;
            P->right  = c;
            G->parent = N;
            G->left   = U;
            G->right  = a;
            if(a) a->parent = G;
            if(b) b->parent = P;
            if(c) c->parent = P;
            N->red = false;
            G->red = true;
            P->red = true;
        }

    }else{ // N is right child of P
        if(P == G->right){
            a = P->left;
            b = N->left;
            c = N->right;
            *gg = P;
            P->parent = G->parent;
            P->left   = G;
            P->right  = N;
            N->parent = P;
            N->left   = b;
            N->right  = c;
            G->parent = P;
            G->left   = U;
            G->right  = a;
            if(a) a->parent = G;
            if(b) b->parent = N;
            if(c) c->parent = N;
            P->red = false;
            G->red = true;
            N->red = true;

        }else{ // P is left child of G
            a = P->left;
            b = N->left;
            c = N->right;
            *gg = N;
            N->parent = G->parent;
            N->left   = P;
            N->right  = G;
            P->parent = N;
            P->left   = a;
            P->right  = b;
            G->parent = N;
            G->left   = c;
            G->right  = U;
            if(a) a->parent = P;
            if(b) b->parent = P;
            if(c) c->parent = G;
            N->red = false;
            P->red = true;
            G->red = true;
        }
    }
}
//------------------------------------------------------------------------------

void FontMetrics::fixDoubleRed(Metric* N){
    Metric* P; // Parent
    Metric* G; // Grandparent
    Metric* U; // Uncle

    if(N->red){
        P = N->parent;
        if(P){
            if(P->red){
                G = P->parent;
                if(G){
                    if(P == G->left){
                        U = G->right;
                    }else{
                        U = G->left;
                    }
                    if(U && U->red){
                        G->red = true;
                        P->red = false;
                        U->red = false;
                        fixDoubleRed(G);
                    }else{
                        restructure(N);
                    }
                }else{ // No grandparent
                    P->red = false;
                }
            }
        }else{ // No parent
            N->red = false;
        }
    }
}
//------------------------------------------------------------------------------

bool FontMetrics::insert(Metric* Node){
    Metric* temp;

    if(!metrics){
        Node->red = false;
        metrics   = Node;
        theGlyphCount++;
        return true;
    }

    Node->left  = 0;
    Node->right = 0;
    Node->red   = true; // Insert a red node to maintain black depth

    temp = metrics;
    while(temp){
        switch(compare(Node->name, temp->name)){
            case 0: // The entry already exists
                return false;

            case -1:
                if(temp->left){
                    temp = temp->left;
                }else{
                    Node->parent = temp;
                    temp->left = Node;
                    fixDoubleRed(Node);
                    theGlyphCount++;
                    return true;
                }
                break;

            case 1:
                if(temp->right){
                    temp = temp->right;
                }else{
                    Node->parent = temp;
                    temp->right  = Node;
                    fixDoubleRed(Node);
                    theGlyphCount++;
                    return true;
                }
                break;

            default:
                break;
        }
    }
    return false;
}
//------------------------------------------------------------------------------

FontMetrics::Metric* FontMetrics::findMetric(const char* name){
    int     c;
    Metric* temp;

    temp = metrics;
    while(temp){
        c = compare(name, temp->name);
        if      (c < 0){
            temp = temp->left;
        }else if(c > 0){
            temp = temp->right;
        }else{
            break;
        }
    }

    return temp;
}
//------------------------------------------------------------------------------

int FontMetrics::compare(const char* s1, const char* s2){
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

bool FontMetrics::getFontMetrics(){
    int    j, l;
    char   string[0x1000];
    double d;

    if(!parser->getKey(string)){
        printf("Error: Key expected\n");
        return false;
    }
    if(compare(string, "StartFontMetrics")){
        printf("Error: \"StartFontMetrics\" expected\n");
        return false;
    }

    parser->getNumber(&d);
    parser->getEndOfLine();

    while(parser->getKey(string)){
        if(!compare(string, "EndFontMetrics")){
            return true;

        }else if(!compare(string, "FontName")){
            if(!parser->getString(string)){
                printf("Metrics Error: Font Name expected\n");
                return false;
            }
            for(l = 0; string[l]; l++);
            if(fontName) delete[] fontName;
            fontName = new char[l+1];
            for(j = 0; j < l; j++){
                fontName[j] = string[j];
            }
            fontName[j] = 0;
            parser->getEndOfLine();

        }else if(!compare(string, "FontBBox")){
            if(!parser->getNumber(&d)){
                printf("Metrics Error: Number expected\n");
                return false;
            }
            box.left   = d;
            if(!parser->getNumber(&d)){
                printf("Metrics Error: Number expected\n");
                return false;
            }
            box.bottom = d;
            if(!parser->getNumber(&d)){
                printf("Metrics Error: Number expected\n");
                return false;
            }
            box.right  = d;
            if(!parser->getNumber(&d)){
                printf("Metrics Error: Number expected\n");
                return false;
            }
            box.top    = d;
            parser->getEndOfLine();

        }else if(!compare(string, "StartCharMetrics")){
            if(!getCharMetrics()){
                printf("Metrics Error: Char Metrics Error\n");
                return false;
            }

        }else if(!compare(string, "StartKernData")){
            if(!getKernData()) return false;

        }else{ // Ignore others
            if(!parser->ignore(string)) return false;
        }
    }

    printf("Metrics Error: \"EndFontMetrics\" expected\n");
    return false;
}
//------------------------------------------------------------------------------

bool FontMetrics::getCharMetrics(){
    int     n;
    int     count;
    char    key [0x100];
    char    name[0x100];
    double  d;
    Metric* temp;
    Metric* temp2;

    parser->getWhiteSpace();
    parser->getInteger   (&count);
    parser->getEndOfLine ();

    if(!characters){
        characters = new Metric*[0x100];
        for(n = 0; n < 0x100; n++){
            characters[n] = 0;
        }
    }

    temp = new Metric;
    while(parser->getKey(key)){
        if(!compare(key, "EndCharMetrics")){
            parser->getEndOfLine();
            delete temp;
            return true;

        }else if(!compare(key, "C")){
            if(!parser->getInteger(&n)) return false;
            temp->code = n;

        }else if(!compare(key, "CH")){
            unsigned n;
            if(!parser->getHexInteger(&n)) return false;
            temp->code = n;

        }else if(!compare(key, "WX")){
            if(!parser->getNumber(&d)) return false;
            temp->advance = d;

        }else if(!compare(key, "N")){
            if(!parser->getName(name)) return false;
            if(temp->name) delete[] temp->name;
            for(n = 0; name[n]; n++);
            temp->name = new char[n+1];
            for(n = 0; name[n]; n++){
                temp->name[n] = name[n];
            }
            temp->name[n] = 0;

        }else if(!compare(key, "B")){
            if(!parser->getNumber(&d)) return false;
            temp->box.left   = d;
            if(!parser->getNumber(&d)) return false;
            temp->box.bottom = d;
            if(!parser->getNumber(&d)) return false;
            temp->box.right  = d;
            if(!parser->getNumber(&d)) return false;
            temp->box.top    = d;
        }

        if(!parser->ignoreCharSection()) return false;

        if(parser->getEndOfLine()){
            if(insert(temp)){
                if(temp->code >= 0x00 && temp->code <= 0xFF){
                    characters[temp->code] = temp;
                }
            }else{
                temp2 = findMetric(temp->name);
                if(temp2){
                    if(temp->code >= 0x00 && temp->code <= 0xFF){
                        characters[temp->code] = temp2;
                    }
                }
                delete temp;
            }
            temp = new Metric;
        }
    }

    return false;
}
//------------------------------------------------------------------------------

bool FontMetrics::getKernData(){
    char key[0x100];

    if(!parser->getEndOfLine()) return false;

    while(parser->getKey(key)){
        if(!compare(key, "EndKernData")){
            parser->getEndOfLine();
            return true;

        }else if(!compare(key, "StartKernPairs")){
            if(!getKernPairs()) return false;

        }else{ // Ignore others
            if(!parser->ignore(key)) return false;
        }
    }

    printf("Kerning Error: \"EndKernData\" expected\n");
    return false;
}
//------------------------------------------------------------------------------

void FontMetrics::addKerning(
    const char* name1,
    const char* name2,
    double      offset
){
    int      n;
    Kerning* temp;
    Metric*  metric;

    metric = findMetric(name1);
    if(metric){
        temp = new Kerning;
        for(n = 0; name2[n]; n++);
        temp->name = new char[n+1];
        for(n = 0; name2[n]; n++){
            temp->name[n] = name2[n];
        }
        temp->name[n] = 0;
        temp->offset = offset;
        if(!insert(metric, temp)){
            // printf("Duplicate Kerning: %s -> %s\n", Name1, Name2);
            delete temp;
        }
    }else{
        // printf("Name1 not found: %s -> %s\n", Name1, Name2);
    }

    if(code(name2) < 0){
        // printf("Name2 not found: %s -> %s\n", Name1, Name2);
    }
}
//------------------------------------------------------------------------------

bool FontMetrics::getKernPairs(){
    int      count;
    char     key  [0x100];
    char     name1[0x100];
    char     name2[0x100];
    double   d;

    parser->getWhiteSpace();
    parser->getInteger   (&count);
    parser->getEndOfLine ();

    while(parser->getKey(key)){
        if(!compare(key, "EndKernPairs")){
            parser->getEndOfLine();
            return true;

        }else if(!compare(key, "KPX")){
            if(!parser->getName     (name1)){
                printf("Kerning Error: Name expected\n");
                return false;
            }
            if(!parser->getName     (name2)){
                printf("Kerning Error: Name expected\n");
                return false;
            }
            if(!parser->getNumber   (&d   )){
                printf("Kerning Error: Number expected\n");
                return false;
            }
            if(!parser->getEndOfLine(     )){
                printf("Kerning Error: End-of-line expected\n");
                return false;
            }
            addKerning(name1, name2, d);

        }else{
            if(!parser->ignore(key)) return false;
        }
    }

    printf("Kerning Error: \"EndKernPairs\" expected\n");
    return false;
}
//------------------------------------------------------------------------------

bool FontMetrics::loadAFM(afm::Parser* parser){
    FontMetrics::parser = parser;
    return getFontMetrics();
}
//------------------------------------------------------------------------------

bool FontMetrics::loadAFM(const char* fileName){
    bool b;

    if(theParser.open(fileName)){
        b = loadAFM(&theParser);
        theParser.close();
        return b;
    }

    return false;
}
//------------------------------------------------------------------------------

void FontMetrics::setEncoding(int code, const char* name){
    int j;

    Metric* temp = findMetric(name);

    if(code >= 0x00 && code <= 0xFF){
        if(!characters){
            characters = new Metric*[0x100];
            for(j = 0; j < 0x100; j++){
                characters[j] = 0;
            }
        }
        if(characters[code]){
            characters[code]->code = -1;
        }
        characters[code] = temp;
    }

    if(temp) temp->code = code;
}
//------------------------------------------------------------------------------

void FontMetrics::setWinANSI(){
    setEncoding(0000, "");
    setEncoding(0001, "dotlessi");
    setEncoding(0002, "caron");
    setEncoding(0003, "");
    setEncoding(0004, "");
    setEncoding(0005, "");
    setEncoding(0006, "");
    setEncoding(0007, "");

    setEncoding(0010, "");
    setEncoding(0011, "");
    setEncoding(0012, "");
    setEncoding(0013, "");
    setEncoding(0014, "");
    setEncoding(0015, "");
    setEncoding(0016, "");
    setEncoding(0017, "");

    setEncoding(0020, "");
    setEncoding(0021, "");
    setEncoding(0022, "");
    setEncoding(0023, "");
    setEncoding(0024, "");
    setEncoding(0025, "");
    setEncoding(0026, "");
    setEncoding(0027, "");

    setEncoding(0030, "");
    setEncoding(0031, "");
    setEncoding(0032, "");
    setEncoding(0033, "");
    setEncoding(0034, "");
    setEncoding(0035, "");
    setEncoding(0036, "");
    setEncoding(0037, "");

    setEncoding(0040, "space");
    setEncoding(0041, "exclam");
    setEncoding(0042, "quotedbl");
    setEncoding(0043, "numbersign");
    setEncoding(0044, "dollar");
    setEncoding(0045, "percent");
    setEncoding(0046, "ampersand");
    setEncoding(0047, "quotesingle");

    setEncoding(0050, "parenleft");
    setEncoding(0051, "parenright");
    setEncoding(0052, "asterisk");
    setEncoding(0053, "plus");
    setEncoding(0054, "comma");
    setEncoding(0055, "hyphen");
    setEncoding(0056, "period");
    setEncoding(0057, "slash");

    setEncoding(0060, "zero");
    setEncoding(0061, "one");
    setEncoding(0062, "two");
    setEncoding(0063, "three");
    setEncoding(0064, "four");
    setEncoding(0065, "five");
    setEncoding(0066, "six");
    setEncoding(0067, "seven");

    setEncoding(0070, "eight");
    setEncoding(0071, "nine");
    setEncoding(0072, "colon");
    setEncoding(0073, "semicolon");
    setEncoding(0074, "less");
    setEncoding(0075, "equal");
    setEncoding(0076, "greater");
    setEncoding(0077, "question");

    setEncoding(0100, "at");
    setEncoding(0101, "A");
    setEncoding(0102, "B");
    setEncoding(0103, "C");
    setEncoding(0104, "D");
    setEncoding(0105, "E");
    setEncoding(0106, "F");
    setEncoding(0107, "G");

    setEncoding(0110, "H");
    setEncoding(0111, "I");
    setEncoding(0112, "J");
    setEncoding(0113, "K");
    setEncoding(0114, "L");
    setEncoding(0115, "M");
    setEncoding(0116, "N");
    setEncoding(0117, "O");

    setEncoding(0120, "P");
    setEncoding(0121, "Q");
    setEncoding(0122, "R");
    setEncoding(0123, "S");
    setEncoding(0124, "T");
    setEncoding(0125, "U");
    setEncoding(0126, "V");
    setEncoding(0127, "W");

    setEncoding(0130, "X");
    setEncoding(0131, "Y");
    setEncoding(0132, "Z");
    setEncoding(0133, "bracketleft");
    setEncoding(0134, "backslash");
    setEncoding(0135, "bracketright");
    setEncoding(0136, "asciicircum");
    setEncoding(0137, "underscore");

    setEncoding(0140, "grave");
    setEncoding(0141, "a");
    setEncoding(0142, "b");
    setEncoding(0143, "c");
    setEncoding(0144, "d");
    setEncoding(0145, "e");
    setEncoding(0146, "f");
    setEncoding(0147, "g");

    setEncoding(0150, "h");
    setEncoding(0151, "i");
    setEncoding(0152, "j");
    setEncoding(0153, "k");
    setEncoding(0154, "l");
    setEncoding(0155, "m");
    setEncoding(0156, "n");
    setEncoding(0157, "o");

    setEncoding(0160, "p");
    setEncoding(0161, "q");
    setEncoding(0162, "r");
    setEncoding(0163, "s");
    setEncoding(0164, "t");
    setEncoding(0165, "u");
    setEncoding(0166, "v");
    setEncoding(0167, "w");

    setEncoding(0170, "x");
    setEncoding(0171, "y");
    setEncoding(0172, "z");
    setEncoding(0173, "braceleft");
    setEncoding(0174, "bar");
    setEncoding(0175, "braceright");
    setEncoding(0176, "asciitilde");
    setEncoding(0177, "");

    setEncoding(0200, "Euro");
    setEncoding(0201, "");
    setEncoding(0202, "quotesinglbase");
    setEncoding(0203, "florin");
    setEncoding(0204, "quotedblbase");
    setEncoding(0205, "ellipsis");
    setEncoding(0206, "dagger");
    setEncoding(0207, "daggerdbl");

    setEncoding(0210, "circumflex");
    setEncoding(0211, "perthousand");
    setEncoding(0212, "Scaron");
    setEncoding(0213, "guilsinglleft");
    setEncoding(0214, "OE");
    setEncoding(0215, "");
    setEncoding(0216, "Zcaron");
    setEncoding(0217, "");

    setEncoding(0220, "");
    setEncoding(0221, "quoteleft");
    setEncoding(0222, "quoteright");
    setEncoding(0223, "quotedblleft");
    setEncoding(0224, "quotedblright");
    setEncoding(0225, "bullet");
    setEncoding(0226, "endash");
    setEncoding(0227, "emdash");

    setEncoding(0230, "tilde");
    setEncoding(0231, "trademark");
    setEncoding(0232, "scaron");
    setEncoding(0233, "guilsinglright");
    setEncoding(0234, "oe");
    setEncoding(0235, "");
    setEncoding(0236, "zcaron");
    setEncoding(0237, "Ydieresis");

    setEncoding(0240, "");
    setEncoding(0241, "exclamdown");
    setEncoding(0242, "cent");
    setEncoding(0243, "sterling");
    setEncoding(0244, "currency");
    setEncoding(0245, "yen");
    setEncoding(0246, "brokenbar");
    setEncoding(0247, "section");

    setEncoding(0250, "dieresis");
    setEncoding(0251, "copyright");
    setEncoding(0252, "ordfeminine");
    setEncoding(0253, "guillemotleft");
    setEncoding(0254, "logicalnot");
    setEncoding(0255, "");
    setEncoding(0256, "registered");
    setEncoding(0257, "macron");

    setEncoding(0260, "degree");
    setEncoding(0261, "plusminus");
    setEncoding(0262, "twosuperior");
    setEncoding(0263, "threesuperior");
    setEncoding(0264, "acute");
    setEncoding(0265, "mu");
    setEncoding(0266, "paragraph");
    setEncoding(0267, "periodcentered");

    setEncoding(0270, "cedilla");
    setEncoding(0271, "onesuperior");
    setEncoding(0272, "ordmasculine");
    setEncoding(0273, "guillemotright");
    setEncoding(0274, "onequarter");
    setEncoding(0275, "onehalf");
    setEncoding(0276, "threequarters");
    setEncoding(0277, "questiondown");

    setEncoding(0300, "Agrave");
    setEncoding(0301, "Aacute");
    setEncoding(0302, "Acircumflex");
    setEncoding(0303, "Atilde");
    setEncoding(0304, "Adieresis");
    setEncoding(0305, "Aring");
    setEncoding(0306, "AE");
    setEncoding(0307, "Ccedilla");

    setEncoding(0310, "Egrave");
    setEncoding(0311, "Eacute");
    setEncoding(0312, "Ecircumflex");
    setEncoding(0313, "Edieresis");
    setEncoding(0314, "Igrave");
    setEncoding(0315, "Iacute");
    setEncoding(0316, "Icircumflex");
    setEncoding(0317, "Idieresis");

    setEncoding(0320, "Eth");
    setEncoding(0321, "Ntilde");
    setEncoding(0322, "Ograve");
    setEncoding(0323, "Oacute");
    setEncoding(0324, "Ocircumflex");
    setEncoding(0325, "Otilde");
    setEncoding(0326, "Odieresis");
    setEncoding(0327, "multiply");

    setEncoding(0330, "Oslash");
    setEncoding(0331, "Ugrave");
    setEncoding(0332, "Uacute");
    setEncoding(0333, "Ucircumflex");
    setEncoding(0334, "Udieresis");
    setEncoding(0335, "Yacute");
    setEncoding(0336, "Thorn");
    setEncoding(0337, "germandbls");

    setEncoding(0340, "agrave");
    setEncoding(0341, "aacute");
    setEncoding(0342, "acircumflex");
    setEncoding(0343, "atilde");
    setEncoding(0344, "adieresis");
    setEncoding(0345, "aring");
    setEncoding(0346, "ae");
    setEncoding(0347, "ccedilla");

    setEncoding(0350, "egrave");
    setEncoding(0351, "eacute");
    setEncoding(0352, "ecircumflex");
    setEncoding(0353, "edieresis");
    setEncoding(0354, "igrave");
    setEncoding(0355, "iacute");
    setEncoding(0356, "icircumflex");
    setEncoding(0357, "idieresis");

    setEncoding(0360, "eth");
    setEncoding(0361, "ntilde");
    setEncoding(0362, "ograve");
    setEncoding(0363, "oacute");
    setEncoding(0364, "ocircumflex");
    setEncoding(0365, "otilde");
    setEncoding(0366, "odieresis");
    setEncoding(0367, "divide");

    setEncoding(0370, "oslash");
    setEncoding(0371, "ugrave");
    setEncoding(0372, "uacute");
    setEncoding(0373, "ucircumflex");
    setEncoding(0374, "udieresis");
    setEncoding(0375, "yacute");
    setEncoding(0376, "thorn");
    setEncoding(0377, "ydieresis");
}
//------------------------------------------------------------------------------

bool FontMetrics::hasGlyph(char c){
    if(!characters) return false;
    return characters[(unsigned char)c];
}
//------------------------------------------------------------------------------

unsigned glyphCount(){
    return theGlyphCount;
}
//------------------------------------------------------------------------------

int FontMetrics::code(const char* name){
    Metric* temp = findMetric(name);
    if(temp) return temp->code;
    return -2;
}
//------------------------------------------------------------------------------

void FontMetrics::name(char c, char* name){
    if(!characters) return;
    Metric* metrics = characters[(unsigned char)c];
    if(!metrics) return;

    int j;
    for(j = 0; metrics->name[j]; j++){
        name[j] = metrics->name[j];
    }
    name[j] = 0;
}
//------------------------------------------------------------------------------

double FontMetrics::left(char c){
    if(!characters) return 0;
    Metric* metrics = characters[(unsigned char)c];
    if(!metrics) return 0;
    return metrics->box.left;
}
//------------------------------------------------------------------------------

double FontMetrics::bottom(char c){
    if(!characters) return 0;
    Metric* metrics = characters[(unsigned char)c];
    if(!metrics) return 0;
    return metrics->box.bottom;
}
//------------------------------------------------------------------------------

double FontMetrics::right(char c){
    if(!characters) return 0;
    Metric* metrics = characters[(unsigned char)c];
    if(!metrics) return 0;
    return metrics->box.right;
}
//------------------------------------------------------------------------------

double FontMetrics::top(char c){
    if(!characters) return 0;
    Metric* metrics = characters[(unsigned char)c];
    if(!metrics) return 0;
    return metrics->box.top;
}
//------------------------------------------------------------------------------

double FontMetrics::width(char c){
    if(!characters) return 0;
    Metric* metrics = characters[(unsigned char)c];
    if(!metrics) return 0;
    return metrics->box.right - metrics->box.left;
}
//------------------------------------------------------------------------------

double FontMetrics::height(char c){
    if(!characters) return 0;
    Metric* metrics = characters[(unsigned char)c];
    if(!metrics) return 0;
    return metrics->box.top - metrics->box.bottom;
}
//------------------------------------------------------------------------------

double FontMetrics::advance(char c){
    if(!characters) return 0;
    Metric* metrics = characters[(unsigned char)c];
    if(!metrics) return 0;
    return metrics->advance;
}
//------------------------------------------------------------------------------

double FontMetrics::kerning(char c1, char c2){
    if(!characters) return 0.0;

    int c;

    Metric* m1 = characters[(unsigned char)c1];
    Metric* m2 = characters[(unsigned char)c2];
    Kerning* K;

    if(!m1) return 0.0;
    if(!m2) return 0.0;

    K = m1->kerning;

    while(K){
        c = compare(m2->name, K->name);
        if      (c < 0){
            K = K->left;
        }else if(c > 0){
            K = K->right;
        }else{
            return K->offset;
        }
    }

    return 0.0;
}
//------------------------------------------------------------------------------

void FontMetrics::getRect(
    const char* string,
    double*     left,
    double*     bottom,
    double*     right,
    double*     top
){
    int j;
    for(j = 0; string[j]; j++);

    getRect(string, j, left, bottom, right, top);
}
//------------------------------------------------------------------------------

void FontMetrics::getRect(
    const char* string,
    unsigned    length,
    double*     left,
    double*     bottom,
    double*     right,
    double*     top
){
    if(!characters || !length){
        *left = *bottom = *right = *top = 0.0;
        return;
    }

    double         l = 0.0;
    double         b = 0.0;
    double         r = 0.0;
    double         t = 0.0;
    double         a = 0.0;
    Metric*        metrics;
    unsigned       j;
    unsigned char* s = (unsigned char*)string;

    for(j = 0; j < length; j++){
        metrics = characters[s[j]];
        if(metrics){
            l = metrics->box.left;
            b = metrics->box.bottom;
            t = metrics->box.top;
            r = metrics->box.right;
            a = metrics->advance;
            j++;
            break;
        }
    }

    for(; j < length; j++){
        metrics = characters[s[j]];
        if(metrics){
            if(b > metrics->box.bottom) b = metrics->box.bottom;
            if(t < metrics->box.top   ) t = metrics->box.top;
            r = a + metrics->box.right + kerning(s[j-1], s[j]);
            a = a + metrics->advance;
        }
    }

    *left   = l;
    *bottom = b;
    *right  = r;
    *top    = t;
}
//------------------------------------------------------------------------------

void FontMetrics::addMetric(
    const char* name,
    double      left,
    double      bottom,
    double      right,
    double      top,
    double      advance
){
    int j;

    Metric* temp = new Metric;

    for(j = 0; name[j]; j++);
    temp->name = new char[j+1];

    for(j = 0; name[j]; j++){
        temp->name[j] = name[j];
    }
    temp->name[j] = 0;

    temp->box.left   = left;
    temp->box.bottom = bottom;
    temp->box.right  = right;
    temp->box.top    = top;
    temp->advance    = advance;

    if(!theGlyphCount){ // This is the first glyph
        box.left   =  1e12;
        box.bottom =  1e12;
        box.right  = -1e12;
        box.top    = -1e12;
    }

    if(box.left   > left  ) box.left   = left;
    if(box.bottom > bottom) box.bottom = bottom;
    if(box.right  < right ) box.right  = right;
    if(box.top    < top   ) box.top    = top;

    if(!insert(temp)) delete temp;
}
//------------------------------------------------------------------------------
