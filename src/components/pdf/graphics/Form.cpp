/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "pdf/graphics/Form.h"
using namespace pdf::graphics;
//------------------------------------------------------------------------------

using pdf::structs::TransparencyGroup;
//------------------------------------------------------------------------------

Form::Form(double width, double height):
    type        ("XObject"),
    subtype     ("Form"),
    bounding_box(width, height),
    group       (TransparencyGroup::ColourSpace::Grey)
{
    parameters["Type"]      = &type;
    parameters["Subtype"]   = &subtype;
    parameters["BBox"]      = &bounding_box;
    parameters["Group"]     = &group;
    parameters["Resources"] = &resources;
}
//------------------------------------------------------------------------------

