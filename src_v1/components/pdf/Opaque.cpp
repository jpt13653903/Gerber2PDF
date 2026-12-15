/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "pdf/Opaque.h"
using namespace pdf;
//------------------------------------------------------------------------------

Opaque::Opaque(const char* name){
    object = &dictionary;

    current_stroke_alpha = 1.0;
    current_fill_alpha   = 1.0;

    Opaque::name.set(name);

    dictionary.clear();
    dictionary.add_entry("CA", &current_stroke_alpha);
    dictionary.add_entry("ca", &current_fill_alpha);
}
//------------------------------------------------------------------------------

void Opaque::opacity(double opacity){
    current_stroke_alpha = opacity;
    current_fill_alpha   = opacity;
}
//------------------------------------------------------------------------------

