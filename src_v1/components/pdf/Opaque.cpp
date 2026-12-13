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

