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

#include "pdf/Hyperlink.h"
using namespace pdf;
//------------------------------------------------------------------------------

Hyperlink::Hyperlink(){
    subtype.set("Link");

    border.add(&zero);
    border.add(&zero);
    border.add(&border_width);

    update();
}
//------------------------------------------------------------------------------

void Hyperlink::update(){
    clear();

                           add_entry("Type"   , &type   );
                           add_entry("Subtype", &subtype);
    if(action.get_count()){ add_entry("A"     , &action ); }
                           add_entry("Rect"   , &rect   );
    if(dest  .get_count()){ add_entry("Dest"  , &dest   ); }
                           add_entry("Border" , &border );
}
//------------------------------------------------------------------------------

void Hyperlink::dest_fit(Page* page){
    action.clear();
    dest  .fit  (page);
    update();
}
//------------------------------------------------------------------------------

void Hyperlink::dest_fit_b(Page* page){
    action.clear();
    dest  .fit_b (page);
    update();
}
//------------------------------------------------------------------------------

void Hyperlink::dest_fit_h(Page* page, double top){
    action.clear();
    dest  .fit_h (page, top);
    update();
}
//------------------------------------------------------------------------------

void Hyperlink::dest_fit_v(Page* page, double left){
    action.clear();
    dest  .fit_v (page, left);
    update();
}
//------------------------------------------------------------------------------

void Hyperlink::dest_fit_bh(Page* page, double top){
    action.clear();
    dest  .fit_bh(page, top);
    update();
}
//------------------------------------------------------------------------------

void Hyperlink::dest_fit_bv(Page* page, double left){
    action.clear();
    dest  .fit_bv(page, left);
    update();
}
//------------------------------------------------------------------------------

void Hyperlink::dest_xyz(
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

void Hyperlink::dest_fit_r(
    Page* page,
    double   left,
    double   bottom,
    double   right,
    double   top
){
    action.clear();
    dest  .fit_r (page, left, bottom, right, top);
    update();
}
//------------------------------------------------------------------------------

void Hyperlink::dest_uri(const char* uri){
    dest.clear();

    uri_subtype       .set("URI");
    Hyperlink::uri.set( uri );

    action.add_entry("S"  , & uri_subtype);
    action.add_entry("URI", &(Hyperlink::uri));

    update();
}
//------------------------------------------------------------------------------
