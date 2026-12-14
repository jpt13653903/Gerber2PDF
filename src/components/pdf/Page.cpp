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

#include "pdf/Page.h"
using namespace pdf;
//------------------------------------------------------------------------------

#include "pdf/Pages.h"
//------------------------------------------------------------------------------

Page::Page(bool use_cmyk){
    object = &dictionary;
    type.set("Page");

    group_subtype.set("Transparency");
    if(use_cmyk) group_colour_space.set("DeviceCMYK");
    else         group_colour_space.set("DeviceRGB");

    group.add_entry("S" , &group_subtype);
    group.add_entry("CS", &group_colour_space);
    group.one_line = true;

    parent           = 0;
    contents_pointer = 0;
    update();
}
//------------------------------------------------------------------------------

void Page::update(){
    dictionary.clear();
    dictionary.add_entry("Type", &type);
                               dictionary.add_entry("Group"      , &group         );
    if(parent                ) dictionary.add_entry("Parent"     , parent         );
    if(annotations.get_count()) dictionary.add_entry("Annots"    , &annotations   );
    if(media_box   .has_area ()) dictionary.add_entry("MediaBox" , &media_box     );
    if(contents_pointer       ) dictionary.add_entry("Contents"  , contents_pointer);
    if(resources  .get_count()) dictionary.add_entry("Resources", &resources     );
}
//------------------------------------------------------------------------------

void Page::add_annotation(Annotation* annotation){
    annotations.add(annotation);
}
//------------------------------------------------------------------------------

void Page::set_parent(Pages* parent){
    Page::parent = parent;
    update();
}
//------------------------------------------------------------------------------

void Page::contents(Contents* contents){
    contents_pointer = contents;
    update();
}
//------------------------------------------------------------------------------
