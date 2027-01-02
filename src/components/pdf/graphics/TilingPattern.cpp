/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "pdf/graphics/TilingPattern.h"
using namespace pdf::graphics;
//------------------------------------------------------------------------------

#include <string>

using std::string;
using std::to_string;
//------------------------------------------------------------------------------

TilingPattern::TilingPattern(double size):
    TilingPattern(size, size)
{
}
//------------------------------------------------------------------------------

TilingPattern::TilingPattern(double width, double height):
    type        ("Pattern"),
    pattern_type(1),
    paint_type  (1),
    tiling_type (2),
    bounding_box(width, height),
    x_step      (width),
    y_step      (height)
{
    parameters["Type"]        = &type;
    parameters["PatternType"] = &pattern_type;
    parameters["PaintType"]   = &paint_type;
    parameters["TilingType"]  = &tiling_type;
    parameters["BBox"]        = &bounding_box;
    parameters["XStep"]       = &x_step;
    parameters["YStep"]       = &y_step;
    parameters["Resources"]   = &resources;
}
//------------------------------------------------------------------------------

void TilingPattern::make_checkerboard()
{
    double w  = x_step.value;
    double h  = y_step.value;

    double x = w/2;
    double y = h/2;

    fill_colour(0.6);
    rectangle(0, 0, w, h);
    fill();
    fill_colour(0.4);
    rectangle(0, 0, x, y);
    rectangle(x, y, x, y);
    fill();
}
//------------------------------------------------------------------------------

