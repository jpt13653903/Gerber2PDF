/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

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
