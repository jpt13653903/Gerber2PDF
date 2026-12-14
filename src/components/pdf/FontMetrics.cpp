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

#include "pdf/FontMetrics.h"
using namespace pdf;
//------------------------------------------------------------------------------

#include <stdio.h>
//------------------------------------------------------------------------------

static unsigned the_glyph_count;
//------------------------------------------------------------------------------

FontMetrics::FontMetrics(){
    font_name  = 0;
    metrics    = 0;
    characters = 0;

    the_glyph_count = 0;
}
//------------------------------------------------------------------------------

FontMetrics::~FontMetrics(){
    if(font_name  ) delete[] font_name;
    if(metrics    ) delete   metrics;
    if(characters) delete[]  characters;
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

void FontMetrics::fix_double_red(Metric* container, Kerning* N){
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
                        fix_double_red(container, G);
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
                    fix_double_red(container, Node);
                    return true;
                }
                break;

            case 1:
                if(temp->right){
                    temp = temp->right;
                }else{
                    Node->parent = temp;
                    temp->right  = Node;
                    fix_double_red(container, Node);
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

    the_glyph_count--;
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

void FontMetrics::fix_double_red(Metric* N){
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
                        fix_double_red(G);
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
        the_glyph_count++;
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
                    fix_double_red(Node);
                    the_glyph_count++;
                    return true;
                }
                break;

            case 1:
                if(temp->right){
                    temp = temp->right;
                }else{
                    Node->parent = temp;
                    temp->right  = Node;
                    fix_double_red(Node);
                    the_glyph_count++;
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

FontMetrics::Metric* FontMetrics::find_metric(const char* name){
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

bool FontMetrics::get_font_metrics(){
    int    j, l;
    char   string[0x1000];
    double d;

    if(!parser->get_key(string)){
        printf("Error: Key expected\n");
        return false;
    }
    if(compare(string, "StartFontMetrics")){
        printf("Error: \"StartFontMetrics\" expected\n");
        return false;
    }

    parser->get_number(&d);
    parser->get_end_of_line();

    while(parser->get_key(string)){
        if(!compare(string, "EndFontMetrics")){
            return true;

        }else if(!compare(string, "FontName")){
            if(!parser->get_string(string)){
                printf("Metrics Error: Font Name expected\n");
                return false;
            }
            for(l = 0; string[l]; l++);
            if(font_name) delete[] font_name;
            font_name = new char[l+1];
            for(j = 0; j < l; j++){
                font_name[j] = string[j];
            }
            font_name[j] = 0;
            parser->get_end_of_line();

        }else if(!compare(string, "FontBBox")){
            if(!parser->get_number(&d)){
                printf("Metrics Error: Number expected\n");
                return false;
            }
            box.left   = d;
            if(!parser->get_number(&d)){
                printf("Metrics Error: Number expected\n");
                return false;
            }
            box.bottom = d;
            if(!parser->get_number(&d)){
                printf("Metrics Error: Number expected\n");
                return false;
            }
            box.right  = d;
            if(!parser->get_number(&d)){
                printf("Metrics Error: Number expected\n");
                return false;
            }
            box.top    = d;
            parser->get_end_of_line();

        }else if(!compare(string, "StartCharMetrics")){
            if(!get_char_metrics()){
                printf("Metrics Error: Char Metrics Error\n");
                return false;
            }

        }else if(!compare(string, "StartKernData")){
            if(!get_kern_data()) return false;

        }else{ // Ignore others
            if(!parser->ignore(string)) return false;
        }
    }

    printf("Metrics Error: \"EndFontMetrics\" expected\n");
    return false;
}
//------------------------------------------------------------------------------

bool FontMetrics::get_char_metrics(){
    int     n;
    int     count;
    char    key [0x100];
    char    name[0x100];
    double  d;
    Metric* temp;
    Metric* temp2;

    parser->get_white_space();
    parser->get_integer     (&count);
    parser->get_end_of_line ();

    if(!characters){
        characters = new Metric*[0x100];
        for(n = 0; n < 0x100; n++){
            characters[n] = 0;
        }
    }

    temp = new Metric;
    while(parser->get_key(key)){
        if(!compare(key, "EndCharMetrics")){
            parser->get_end_of_line();
            delete temp;
            return true;

        }else if(!compare(key, "C")){
            if(!parser->get_integer(&n)) return false;
            temp->code = n;

        }else if(!compare(key, "CH")){
            unsigned n;
            if(!parser->get_hex_integer(&n)) return false;
            temp->code = n;

        }else if(!compare(key, "WX")){
            if(!parser->get_number(&d)) return false;
            temp->advance = d;

        }else if(!compare(key, "N")){
            if(!parser->get_name(name)) return false;
            if(temp->name) delete[] temp->name;
            for(n = 0; name[n]; n++);
            temp->name = new char[n+1];
            for(n = 0; name[n]; n++){
                temp->name[n] = name[n];
            }
            temp->name[n] = 0;

        }else if(!compare(key, "B")){
            if(!parser->get_number(&d)) return false;
            temp->box.left   = d;
            if(!parser->get_number(&d)) return false;
            temp->box.bottom = d;
            if(!parser->get_number(&d)) return false;
            temp->box.right  = d;
            if(!parser->get_number(&d)) return false;
            temp->box.top    = d;
        }

        if(!parser->ignore_char_section()) return false;

        if(parser->get_end_of_line()){
            if(insert(temp)){
                if(temp->code >= 0x00 && temp->code <= 0xFF){
                    characters[temp->code] = temp;
                }
            }else{
                temp2 = find_metric(temp->name);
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

bool FontMetrics::get_kern_data(){
    char key[0x100];

    if(!parser->get_end_of_line()) return false;

    while(parser->get_key(key)){
        if(!compare(key, "EndKernData")){
            parser->get_end_of_line();
            return true;

        }else if(!compare(key, "StartKernPairs")){
            if(!get_kern_pairs()) return false;

        }else{ // Ignore others
            if(!parser->ignore(key)) return false;
        }
    }

    printf("Kerning Error: \"EndKernData\" expected\n");
    return false;
}
//------------------------------------------------------------------------------

void FontMetrics::add_kerning(
    const char* name1,
    const char* name2,
    double      offset
){
    int      n;
    Kerning* temp;
    Metric*  metric;

    metric = find_metric(name1);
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

bool FontMetrics::get_kern_pairs(){
    int      count;
    char     key  [0x100];
    char     name1[0x100];
    char     name2[0x100];
    double   d;

    parser->get_white_space();
    parser->get_integer     (&count);
    parser->get_end_of_line ();

    while(parser->get_key(key)){
        if(!compare(key, "EndKernPairs")){
            parser->get_end_of_line();
            return true;

        }else if(!compare(key, "KPX")){
            if(!parser->get_name     (name1)){
                printf("Kerning Error: Name expected\n");
                return false;
            }
            if(!parser->get_name     (name2)){
                printf("Kerning Error: Name expected\n");
                return false;
            }
            if(!parser->get_number   (&d   )){
                printf("Kerning Error: Number expected\n");
                return false;
            }
            if(!parser->get_end_of_line(     )){
                printf("Kerning Error: End-of-line expected\n");
                return false;
            }
            add_kerning(name1, name2, d);

        }else{
            if(!parser->ignore(key)) return false;
        }
    }

    printf("Kerning Error: \"EndKernPairs\" expected\n");
    return false;
}
//------------------------------------------------------------------------------

bool FontMetrics::load_afm(afm::Parser* parser){
    FontMetrics::parser = parser;
    return get_font_metrics();
}
//------------------------------------------------------------------------------

bool FontMetrics::load_afm(const char* file_name){
    bool b;

    if(the_parser.open(file_name)){
        b = load_afm(&the_parser);
        the_parser.close();
        return b;
    }

    return false;
}
//------------------------------------------------------------------------------

void FontMetrics::set_encoding(int code, const char* name){
    int j;

    Metric* temp = find_metric(name);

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

void FontMetrics::set_win_ansi(){
    set_encoding(0000, "");
    set_encoding(0001, "dotlessi");
    set_encoding(0002, "caron");
    set_encoding(0003, "");
    set_encoding(0004, "");
    set_encoding(0005, "");
    set_encoding(0006, "");
    set_encoding(0007, "");

    set_encoding(0010, "");
    set_encoding(0011, "");
    set_encoding(0012, "");
    set_encoding(0013, "");
    set_encoding(0014, "");
    set_encoding(0015, "");
    set_encoding(0016, "");
    set_encoding(0017, "");

    set_encoding(0020, "");
    set_encoding(0021, "");
    set_encoding(0022, "");
    set_encoding(0023, "");
    set_encoding(0024, "");
    set_encoding(0025, "");
    set_encoding(0026, "");
    set_encoding(0027, "");

    set_encoding(0030, "");
    set_encoding(0031, "");
    set_encoding(0032, "");
    set_encoding(0033, "");
    set_encoding(0034, "");
    set_encoding(0035, "");
    set_encoding(0036, "");
    set_encoding(0037, "");

    set_encoding(0040, "space");
    set_encoding(0041, "exclam");
    set_encoding(0042, "quotedbl");
    set_encoding(0043, "numbersign");
    set_encoding(0044, "dollar");
    set_encoding(0045, "percent");
    set_encoding(0046, "ampersand");
    set_encoding(0047, "quotesingle");

    set_encoding(0050, "parenleft");
    set_encoding(0051, "parenright");
    set_encoding(0052, "asterisk");
    set_encoding(0053, "plus");
    set_encoding(0054, "comma");
    set_encoding(0055, "hyphen");
    set_encoding(0056, "period");
    set_encoding(0057, "slash");

    set_encoding(0060, "zero");
    set_encoding(0061, "one");
    set_encoding(0062, "two");
    set_encoding(0063, "three");
    set_encoding(0064, "four");
    set_encoding(0065, "five");
    set_encoding(0066, "six");
    set_encoding(0067, "seven");

    set_encoding(0070, "eight");
    set_encoding(0071, "nine");
    set_encoding(0072, "colon");
    set_encoding(0073, "semicolon");
    set_encoding(0074, "less");
    set_encoding(0075, "equal");
    set_encoding(0076, "greater");
    set_encoding(0077, "question");

    set_encoding(0100, "at");
    set_encoding(0101, "A");
    set_encoding(0102, "B");
    set_encoding(0103, "C");
    set_encoding(0104, "D");
    set_encoding(0105, "E");
    set_encoding(0106, "F");
    set_encoding(0107, "G");

    set_encoding(0110, "H");
    set_encoding(0111, "I");
    set_encoding(0112, "J");
    set_encoding(0113, "K");
    set_encoding(0114, "L");
    set_encoding(0115, "M");
    set_encoding(0116, "N");
    set_encoding(0117, "O");

    set_encoding(0120, "P");
    set_encoding(0121, "Q");
    set_encoding(0122, "R");
    set_encoding(0123, "S");
    set_encoding(0124, "T");
    set_encoding(0125, "U");
    set_encoding(0126, "V");
    set_encoding(0127, "W");

    set_encoding(0130, "X");
    set_encoding(0131, "Y");
    set_encoding(0132, "Z");
    set_encoding(0133, "bracketleft");
    set_encoding(0134, "backslash");
    set_encoding(0135, "bracketright");
    set_encoding(0136, "asciicircum");
    set_encoding(0137, "underscore");

    set_encoding(0140, "grave");
    set_encoding(0141, "a");
    set_encoding(0142, "b");
    set_encoding(0143, "c");
    set_encoding(0144, "d");
    set_encoding(0145, "e");
    set_encoding(0146, "f");
    set_encoding(0147, "g");

    set_encoding(0150, "h");
    set_encoding(0151, "i");
    set_encoding(0152, "j");
    set_encoding(0153, "k");
    set_encoding(0154, "l");
    set_encoding(0155, "m");
    set_encoding(0156, "n");
    set_encoding(0157, "o");

    set_encoding(0160, "p");
    set_encoding(0161, "q");
    set_encoding(0162, "r");
    set_encoding(0163, "s");
    set_encoding(0164, "t");
    set_encoding(0165, "u");
    set_encoding(0166, "v");
    set_encoding(0167, "w");

    set_encoding(0170, "x");
    set_encoding(0171, "y");
    set_encoding(0172, "z");
    set_encoding(0173, "braceleft");
    set_encoding(0174, "bar");
    set_encoding(0175, "braceright");
    set_encoding(0176, "asciitilde");
    set_encoding(0177, "");

    set_encoding(0200, "Euro");
    set_encoding(0201, "");
    set_encoding(0202, "quotesinglbase");
    set_encoding(0203, "florin");
    set_encoding(0204, "quotedblbase");
    set_encoding(0205, "ellipsis");
    set_encoding(0206, "dagger");
    set_encoding(0207, "daggerdbl");

    set_encoding(0210, "circumflex");
    set_encoding(0211, "perthousand");
    set_encoding(0212, "Scaron");
    set_encoding(0213, "guilsinglleft");
    set_encoding(0214, "OE");
    set_encoding(0215, "");
    set_encoding(0216, "Zcaron");
    set_encoding(0217, "");

    set_encoding(0220, "");
    set_encoding(0221, "quoteleft");
    set_encoding(0222, "quoteright");
    set_encoding(0223, "quotedblleft");
    set_encoding(0224, "quotedblright");
    set_encoding(0225, "bullet");
    set_encoding(0226, "endash");
    set_encoding(0227, "emdash");

    set_encoding(0230, "tilde");
    set_encoding(0231, "trademark");
    set_encoding(0232, "scaron");
    set_encoding(0233, "guilsinglright");
    set_encoding(0234, "oe");
    set_encoding(0235, "");
    set_encoding(0236, "zcaron");
    set_encoding(0237, "Ydieresis");

    set_encoding(0240, "");
    set_encoding(0241, "exclamdown");
    set_encoding(0242, "cent");
    set_encoding(0243, "sterling");
    set_encoding(0244, "currency");
    set_encoding(0245, "yen");
    set_encoding(0246, "brokenbar");
    set_encoding(0247, "section");

    set_encoding(0250, "dieresis");
    set_encoding(0251, "copyright");
    set_encoding(0252, "ordfeminine");
    set_encoding(0253, "guillemotleft");
    set_encoding(0254, "logicalnot");
    set_encoding(0255, "");
    set_encoding(0256, "registered");
    set_encoding(0257, "macron");

    set_encoding(0260, "degree");
    set_encoding(0261, "plusminus");
    set_encoding(0262, "twosuperior");
    set_encoding(0263, "threesuperior");
    set_encoding(0264, "acute");
    set_encoding(0265, "mu");
    set_encoding(0266, "paragraph");
    set_encoding(0267, "periodcentered");

    set_encoding(0270, "cedilla");
    set_encoding(0271, "onesuperior");
    set_encoding(0272, "ordmasculine");
    set_encoding(0273, "guillemotright");
    set_encoding(0274, "onequarter");
    set_encoding(0275, "onehalf");
    set_encoding(0276, "threequarters");
    set_encoding(0277, "questiondown");

    set_encoding(0300, "Agrave");
    set_encoding(0301, "Aacute");
    set_encoding(0302, "Acircumflex");
    set_encoding(0303, "Atilde");
    set_encoding(0304, "Adieresis");
    set_encoding(0305, "Aring");
    set_encoding(0306, "AE");
    set_encoding(0307, "Ccedilla");

    set_encoding(0310, "Egrave");
    set_encoding(0311, "Eacute");
    set_encoding(0312, "Ecircumflex");
    set_encoding(0313, "Edieresis");
    set_encoding(0314, "Igrave");
    set_encoding(0315, "Iacute");
    set_encoding(0316, "Icircumflex");
    set_encoding(0317, "Idieresis");

    set_encoding(0320, "Eth");
    set_encoding(0321, "Ntilde");
    set_encoding(0322, "Ograve");
    set_encoding(0323, "Oacute");
    set_encoding(0324, "Ocircumflex");
    set_encoding(0325, "Otilde");
    set_encoding(0326, "Odieresis");
    set_encoding(0327, "multiply");

    set_encoding(0330, "Oslash");
    set_encoding(0331, "Ugrave");
    set_encoding(0332, "Uacute");
    set_encoding(0333, "Ucircumflex");
    set_encoding(0334, "Udieresis");
    set_encoding(0335, "Yacute");
    set_encoding(0336, "Thorn");
    set_encoding(0337, "germandbls");

    set_encoding(0340, "agrave");
    set_encoding(0341, "aacute");
    set_encoding(0342, "acircumflex");
    set_encoding(0343, "atilde");
    set_encoding(0344, "adieresis");
    set_encoding(0345, "aring");
    set_encoding(0346, "ae");
    set_encoding(0347, "ccedilla");

    set_encoding(0350, "egrave");
    set_encoding(0351, "eacute");
    set_encoding(0352, "ecircumflex");
    set_encoding(0353, "edieresis");
    set_encoding(0354, "igrave");
    set_encoding(0355, "iacute");
    set_encoding(0356, "icircumflex");
    set_encoding(0357, "idieresis");

    set_encoding(0360, "eth");
    set_encoding(0361, "ntilde");
    set_encoding(0362, "ograve");
    set_encoding(0363, "oacute");
    set_encoding(0364, "ocircumflex");
    set_encoding(0365, "otilde");
    set_encoding(0366, "odieresis");
    set_encoding(0367, "divide");

    set_encoding(0370, "oslash");
    set_encoding(0371, "ugrave");
    set_encoding(0372, "uacute");
    set_encoding(0373, "ucircumflex");
    set_encoding(0374, "udieresis");
    set_encoding(0375, "yacute");
    set_encoding(0376, "thorn");
    set_encoding(0377, "ydieresis");
}
//------------------------------------------------------------------------------

bool FontMetrics::has_glyph(char c){
    if(!characters) return false;
    return characters[(unsigned char)c];
}
//------------------------------------------------------------------------------

unsigned glyph_count(){
    return the_glyph_count;
}
//------------------------------------------------------------------------------

int FontMetrics::code(const char* name){
    Metric* temp = find_metric(name);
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

void FontMetrics::get_rect(
    const char* string,
    double*     left,
    double*     bottom,
    double*     right,
    double*     top
){
    int j;
    for(j = 0; string[j]; j++);

    get_rect(string, j, left, bottom, right, top);
}
//------------------------------------------------------------------------------

void FontMetrics::get_rect(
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

void FontMetrics::add_metric(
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

    if(!the_glyph_count){ // This is the first glyph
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
