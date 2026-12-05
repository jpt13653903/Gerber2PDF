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

#include "Form.h"
using namespace pdf;
//------------------------------------------------------------------------------

Form::Form(const char* name, bool useCMYK): Contents(useCMYK){
    type   .set("XObject");
    subType.set("Form");

    groupSubtype.set("Transparency");

    group.addEntry("S", &groupSubtype);
    group.oneLine = true;

    Form::name.set(name);

    update();
}
//------------------------------------------------------------------------------

void Form::update(){
    dictionary.clear();
    dictionary.addEntry("Type"   , &type);
    dictionary.addEntry("Subtype", &subType);
    dictionary.addEntry("BBox"   , &bBox);
    dictionary.addEntry("Group"  , &group);
    dictionary.addEntry("Length" , &length);

    if(!filter   .empty   ()) dictionary.addEntry("Filter"   , &filter);
    if( resources.getCount()) dictionary.addEntry("Resources", &resources);
}
//------------------------------------------------------------------------------
