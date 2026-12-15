/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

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
