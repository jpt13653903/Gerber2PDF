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

#include "OutlineItems.h"
using namespace pdf;
//------------------------------------------------------------------------------

OutlineItems::OutlineItems(){
    colourArray.add(&red);
    colourArray.add(&green);
    colourArray.add(&blue);

    update();
}
//------------------------------------------------------------------------------

void OutlineItems::update(){
    dictionary.clear();

    if(title.empty()) title.set("          ");

    if(red      .value != 0.0 ||
       green    .value != 0.0 ||
       blue     .value != 0.0 ) dictionary.addEntry("C", &colourArray);
    if(fontFlags.value != 0.0 ) dictionary.addEntry("F", &fontFlags);

    if(dest .getCount()){ dictionary.addEntry("Dest"  , &dest  ); }
    if(prev            ){ dictionary.addEntry("Prev"  ,  prev  ); }
    if(next            ){ dictionary.addEntry("Next"  ,  next  ); }
    if(last            ){ dictionary.addEntry("Last"  ,  last  ); }
    if(first           ){ dictionary.addEntry("First" ,  first ); }
                                                dictionary.addEntry("Title" , &title );
    if(count.value != 0){ dictionary.addEntry("Count" , &count ); }
    if(parent          ){ dictionary.addEntry("Parent",  parent); }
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
    int f     = fontFlags.value;
    f        |= 1;
    fontFlags = f;

    update();
}
//------------------------------------------------------------------------------

void OutlineItems::bold(){
    int f     = fontFlags.value;
    f        |= 2;
    fontFlags = f;

    update();
}
//------------------------------------------------------------------------------

void OutlineItems::destFit(Page* page){
    dest.fit(page);
    update();
}
//------------------------------------------------------------------------------

void OutlineItems::destFitB(Page* page){
    dest.fitB(page);
    update();
}
//------------------------------------------------------------------------------

void OutlineItems::destFitH(Page* page, double top){
    dest.fitH(page, top);
    update();
}
//------------------------------------------------------------------------------

void OutlineItems::destFitV(Page* page, double left){
    dest.fitV(page, left);
    update();
}
//------------------------------------------------------------------------------

void OutlineItems::destFitBH(Page* page, double top){
    dest.fitBH(page, top);
    update();
}
//------------------------------------------------------------------------------

void OutlineItems::destFitBV(Page* page, double left){
    dest.fitBV(page, left);
    update();
}
//------------------------------------------------------------------------------

void OutlineItems::destXYZ(
    Page* page,
    double   left,
    double   top,
    double   zoom
){
    dest.xyz(page, left, top, zoom);
    update();
}
//------------------------------------------------------------------------------

void OutlineItems::destFitR(
    Page* page,
    double   left,
    double   bottom,
    double   right,
    double   top
){
    dest.fitR(page, left, bottom, right, top);
    update();
}
//------------------------------------------------------------------------------
