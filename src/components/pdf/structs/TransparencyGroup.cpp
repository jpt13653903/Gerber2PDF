/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "pdf/structs/TransparencyGroup.h"
using namespace pdf::structs;
//------------------------------------------------------------------------------

using std::string;
//------------------------------------------------------------------------------

TransparencyGroup::TransparencyGroup(ColourSpace colour_space):
    type    ("Group"),
    subtype ("Transparency"),
    isolated(false),
    knockout(false)
{
    oneline = true;

    switch(colour_space){
        case ColourSpace::Grey: this->colour_space.value = "DeviceGray"; break;
        case ColourSpace::Rgb:  this->colour_space.value = "DeviceRGB" ; break;
        case ColourSpace::Cmyk: this->colour_space.value = "DeviceCMYK"; break;
        default:;
    }

    (*this)["Type"] = &type;
    (*this)["S"]    = &subtype;
    (*this)["CS"]   = &this->colour_space;
}
//------------------------------------------------------------------------------

void TransparencyGroup::make_isolated()
{
    isolated.value = true;
    (*this)["I"]   = &isolated;
}
//------------------------------------------------------------------------------

void TransparencyGroup::make_knockout()
{
    knockout.value = true;
    (*this)["K"]   = &knockout;
}
//------------------------------------------------------------------------------

