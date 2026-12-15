/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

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
