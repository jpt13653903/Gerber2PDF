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

#include "Page.h"
using namespace pdf;
//------------------------------------------------------------------------------

Page::Page(bool useCMYK){
    object = &dictionary;
    type.set("Page");

    groupSubtype.set("Transparency");
    if(useCMYK) groupColourSpace.set("DeviceCMYK");
    else        groupColourSpace.set("DeviceRGB");

    group.addEntry("S" , &groupSubtype);
    group.addEntry("CS", &groupColourSpace);
    group.oneLine = true;

    parent          = 0;
    contentsPointer = 0;
    update();
}
//------------------------------------------------------------------------------

void Page::update(){
    dictionary.clear();
    dictionary.addEntry("Type", &type);
                               dictionary.addEntry("Group"    , &group         );
    if(parent                ) dictionary.addEntry("Parent"   , parent         );
    if(annotations.getCount()) dictionary.addEntry("Annots"   , &annotations   );
    if(mediaBox   .hasArea ()) dictionary.addEntry("MediaBox" , &mediaBox      );
    if(contentsPointer       ) dictionary.addEntry("Contents" , contentsPointer);
    if(resources  .getCount()) dictionary.addEntry("Resources", &resources     );
}
//------------------------------------------------------------------------------

void Page::addAnnotation(Annotation* annotation){
    annotations.add(annotation);
}
//------------------------------------------------------------------------------

void Page::setParent(Pages* parent){
    Page::parent = parent;
    update();
}
//------------------------------------------------------------------------------

void Page::contents(Contents* contents){
    contentsPointer = contents;
    update();
}
//------------------------------------------------------------------------------
