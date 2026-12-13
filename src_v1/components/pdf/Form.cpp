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

#include "pdf/Form.h"
using namespace pdf;
//------------------------------------------------------------------------------

Form::Form(const char* name, bool use_cmyk): Contents(use_cmyk){
    type   .set("XObject");
    sub_type.set("Form");

    group_subtype.set("Transparency");

    group.add_entry("S", &group_subtype);
    group.one_line = true;

    Form::name.set(name);

    update();
}
//------------------------------------------------------------------------------

void Form::update(){
    dictionary.clear();
    dictionary.add_entry("Type"   , &type);
    dictionary.add_entry("Subtype", &sub_type);
    dictionary.add_entry("BBox"   , &bbox);
    dictionary.add_entry("Group"  , &group);
    dictionary.add_entry("Length" , &length);

    if(!filter   .empty   ()) dictionary.add_entry("Filter"   , &filter);
    if( resources.get_count()) dictionary.add_entry("Resources", &resources);
}
//------------------------------------------------------------------------------
