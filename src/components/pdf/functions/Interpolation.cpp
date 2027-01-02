/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "pdf/functions/Interpolation.h"
using namespace pdf::functions;
//------------------------------------------------------------------------------

using std::string;
//------------------------------------------------------------------------------

Interpolation::Interpolation():
    Interpolation(0, 1, 0, 1, 1)
{
}
//------------------------------------------------------------------------------

Interpolation::Interpolation(double c0, double c1):
    Interpolation(0, 1, c0, c1, 1)
{
}
//------------------------------------------------------------------------------

Interpolation::Interpolation(double c0, double c1, double N):
    Interpolation(0, 1, c0, c1, N)
{
}
//------------------------------------------------------------------------------

Interpolation::Interpolation(double domain_min, double domain_max, double c0, double c1, double N):
    type(2),
    domain_min(domain_min), domain_max(domain_max),
    c0(c0), c1(c1), N(N)
{
    (*this)["FunctionType"] = &type;
    (*this)["Domain"]       = &domain;
    (*this)["C0"]           = &c0_array;
    (*this)["C1"]           = &c1_array;
    (*this)["N"]            = &this->N;

    domain.items.push_back(&this->domain_min);
    domain.items.push_back(&this->domain_max);

    c0_array.items.push_back(&this->c0);
    c1_array.items.push_back(&this->c1);
}
//------------------------------------------------------------------------------

