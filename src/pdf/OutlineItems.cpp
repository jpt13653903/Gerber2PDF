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

#include "pdf/OutlineItems.h"
using namespace pdf;
//------------------------------------------------------------------------------

OutlineItems::OutlineItems(){
    colour_array.add(&red);
    colour_array.add(&green);
    colour_array.add(&blue);

    update();
}
//------------------------------------------------------------------------------

void OutlineItems::update(){
    dictionary.clear();

    if(title.empty()) title.set("          ");

    if(red      .value != 0.0 ||
       green    .value != 0.0 ||
       blue     .value != 0.0 ) dictionary.add_entry("C", &colour_array);
    if(font_flags.value != 0.0 ) dictionary.add_entry("F", &font_flags);

    if(dest .get_count()){ dictionary.add_entry("Dest" , &dest  ); }
    if(prev            ){ dictionary.add_entry("Prev"  ,  prev  ); }
    if(next            ){ dictionary.add_entry("Next"  ,  next  ); }
    if(last            ){ dictionary.add_entry("Last"  ,  last  ); }
    if(first           ){ dictionary.add_entry("First" ,  first ); }
                                                dictionary.add_entry("Title" , &title );
    if(count.value != 0){ dictionary.add_entry("Count" , &count ); }
    if(parent          ){ dictionary.add_entry("Parent",  parent); }
}
//------------------------------------------------------------------------------

void OutlineItems::colour(double red, double green, double blue){
    OutlineItems::red   = red;
    OutlineItems::green = green;
    OutlineItems::blue  = blue;

    update();
}
//------------------------------------------------------------------------------

void OutlineItems::italic(){
    int f     = font_flags.value;
    f        |= 1;
    font_flags = f;

    update();
}
//------------------------------------------------------------------------------

void OutlineItems::bold(){
    int f     = font_flags.value;
    f        |= 2;
    font_flags = f;

    update();
}
//------------------------------------------------------------------------------

void OutlineItems::dest_fit(Page* page){
    dest.fit(page);
    update();
}
//------------------------------------------------------------------------------

void OutlineItems::dest_fit_b(Page* page){
    dest.fit_b(page);
    update();
}
//------------------------------------------------------------------------------

void OutlineItems::dest_fit_h(Page* page, double top){
    dest.fit_h(page, top);
    update();
}
//------------------------------------------------------------------------------

void OutlineItems::dest_fit_v(Page* page, double left){
    dest.fit_v(page, left);
    update();
}
//------------------------------------------------------------------------------

void OutlineItems::dest_fit_bh(Page* page, double top){
    dest.fit_bh(page, top);
    update();
}
//------------------------------------------------------------------------------

void OutlineItems::dest_fit_bv(Page* page, double left){
    dest.fit_bv(page, left);
    update();
}
//------------------------------------------------------------------------------

void OutlineItems::dest_xyz(
    Page* page,
    double   left,
    double   top,
    double   zoom
){
    dest.xyz(page, left, top, zoom);
    update();
}
//------------------------------------------------------------------------------

void OutlineItems::dest_fit_r(
    Page* page,
    double   left,
    double   bottom,
    double   right,
    double   top
){
    dest.fit_r(page, left, bottom, right, top);
    update();
}
//------------------------------------------------------------------------------
