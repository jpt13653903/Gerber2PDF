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

#include "pdf/Dest.h"
using namespace pdf;
//------------------------------------------------------------------------------

void Dest::fit(Page* page){
    Dest::page = page;
    style.set("Fit");

    clear();
    add(Dest::page);
    add(&style);
}
//------------------------------------------------------------------------------

void Dest::fit_b(Page* page){
    Dest::page = page;
    style.set("FitB");

    clear();
    add(Dest::page);
    add(&style);
}
//------------------------------------------------------------------------------

void Dest::fit_h(Page* page, double top){
    Dest::page = page;
    style.set("FitH");
    number[0] = top;

    clear();
    add(Dest::page);
    add(&style);
    add(number);
}
//------------------------------------------------------------------------------

void Dest::fit_v(Page* page, double left){
    Dest::page = page;
    style.set("FitV");
    number[0] = left;

    clear();
    add(Dest::page);
    add(&style);
}
//------------------------------------------------------------------------------

void Dest::fit_bh(Page* page, double top){
    Dest::page = page;
    style.set("FitBH");
    number[0] = top;

    clear();
    add(Dest::page);
    add(&style);
    add(number);
}
//------------------------------------------------------------------------------

void Dest::fit_bv(Page* page, double left){
    Dest::page = page;
    style.set("FitBV");
    number[0] = left;

    clear();
    add(Dest::page);
    add(&style);
    add(number);
}
//------------------------------------------------------------------------------

void Dest::xyz(
    Page* page,
    double   left,
    double   top,
    double   zoom
){
    Dest::page = page;
    style.set("XYZ");
    number[0] = left;
    number[1] = top;
    number[2] = zoom;

    clear();
    add(Dest::page);
    add(&style);
    add(number  );
    add(number+1);
    add(number+2);
}
//------------------------------------------------------------------------------

void Dest::fit_r(
    Page* page,
    double   left,
    double   bottom,
    double   right,
    double   top
){
    Dest::page = page;
    style.set("FitR");
    number[0] = left;
    number[1] = bottom;
    number[2] = right;
    number[3] = top;

    clear();
    add(Dest::page);
    add(&style);
    add(number  );
    add(number+1);
    add(number+2);
    add(number+3);
}
//------------------------------------------------------------------------------
