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

#include "Hyperlink.h"
using namespace pdf;
//------------------------------------------------------------------------------

Hyperlink::Hyperlink(){
    subtype.set("Link");

    border.add(&zero);
    border.add(&zero);
    border.add(&borderWidth);

    update();
}
//------------------------------------------------------------------------------

void Hyperlink::update(){
    clear();

                           addEntry("Type"   , &type   );
                           addEntry("Subtype", &subtype);
    if(action.getCount()){ addEntry("A"      , &action ); }
                           addEntry("Rect"   , &rect   );
    if(dest  .getCount()){ addEntry("Dest"   , &dest   ); }
                           addEntry("Border" , &border );
}
//------------------------------------------------------------------------------

void Hyperlink::destFit(Page* page){
    action.clear();
    dest  .fit  (page);
    update();
}
//------------------------------------------------------------------------------

void Hyperlink::destFitB(Page* page){
    action.clear();
    dest  .fitB (page);
    update();
}
//------------------------------------------------------------------------------

void Hyperlink::destFitH(Page* page, double top){
    action.clear();
    dest  .fitH (page, top);
    update();
}
//------------------------------------------------------------------------------

void Hyperlink::destFitV(Page* page, double left){
    action.clear();
    dest  .fitV (page, left);
    update();
}
//------------------------------------------------------------------------------

void Hyperlink::destFitBH(Page* page, double top){
    action.clear();
    dest  .fitBH(page, top);
    update();
}
//------------------------------------------------------------------------------

void Hyperlink::destFitBV(Page* page, double left){
    action.clear();
    dest  .fitBV(page, left);
    update();
}
//------------------------------------------------------------------------------

void Hyperlink::destXYZ(
    Page* page,
    double   left,
    double   top,
    double   zoom
){
    action.clear();
    dest  .xyz  (page, left, top, zoom);
    update();
}
//------------------------------------------------------------------------------

void Hyperlink::destFitR(
    Page* page,
    double   left,
    double   bottom,
    double   right,
    double   top
){
    action.clear();
    dest  .fitR (page, left, bottom, right, top);
    update();
}
//------------------------------------------------------------------------------

void Hyperlink::destURI(const char* uri){
    dest.clear();

    uriSubtype       .set("URI");
    Hyperlink::uri.set( uri );

    action.addEntry("S"  , & uriSubtype);
    action.addEntry("URI", &(Hyperlink::uri));

    update();
}
//------------------------------------------------------------------------------
