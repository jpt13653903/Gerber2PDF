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

#include "pdf/Rectangle.h"
using namespace pdf;
//------------------------------------------------------------------------------

Rectangle::Rectangle(){
    add(&left);
    add(&bottom);
    add(&right);
    add(&top);
}
//------------------------------------------------------------------------------

void Rectangle::set_a4(){
    set_mm(0, 0, 210, 297);
}
//------------------------------------------------------------------------------

void Rectangle::set_a4_landscape(){
    set_mm(0, 0, 297, 210);
}
//------------------------------------------------------------------------------

void Rectangle::set_mm(double left, double bottom, double right, double top){
    set(
        left  /25.4*72.0,
        bottom/25.4*72.0,
        right /25.4*72.0,
        top   /25.4*72.0
    );
}
//------------------------------------------------------------------------------

void Rectangle::set(
    double left,
    double bottom,
    double right,
    double top
){
    Rectangle::left  .value = left;
    Rectangle::bottom.value = bottom;
    Rectangle::right .value = right;
    Rectangle::top   .value = top;
}
//------------------------------------------------------------------------------

bool Rectangle::has_area(){
    if(fabs(right.value - left  .value) > 0.0 &&
          fabs(top  .value - bottom.value) > 0.0 ){
        return true;
    }
    return false;
}
//------------------------------------------------------------------------------
