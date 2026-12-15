/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "pdf/Annotation.h"
using namespace pdf;
//------------------------------------------------------------------------------

Annotation::Annotation(){
    type.set("Annot");
}
//------------------------------------------------------------------------------

void Annotation::update(){
    clear();
    add_entry("Type"   , &type);
    add_entry("Subtype", &subtype);
    add_entry("Rect"   , &rect);
}
//------------------------------------------------------------------------------
