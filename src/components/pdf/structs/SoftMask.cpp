/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "pdf/structs/SoftMask.h"
using namespace pdf::structs;
//------------------------------------------------------------------------------

using std::string;
//------------------------------------------------------------------------------

SoftMask::SoftMask():
    type   ("Mask"),
    subtype("Luminosity"),
    colour(0)
{
    (*this)["Type"] = &type;
    (*this)["S"]    = &subtype;
    (*this)["BC"]   = &backdrop;

    backdrop.items.push_back(&colour);
}
//------------------------------------------------------------------------------

void SoftMask::set_form(const objects::Indirect& form)
{
    (*this)["G"] = &form;
}
//------------------------------------------------------------------------------

void SoftMask::set_transfer_function(const objects::Indirect& function)
{
    (*this)["TR"] = &function;
}
//------------------------------------------------------------------------------

