/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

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
