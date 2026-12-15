/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "gerber/Render.h"
using namespace gerber;
//------------------------------------------------------------------------------

Render::Render(){
    command = Command::BeginLine;

    X = Y = W = H = A = 0.0;
    end.X = end.Y = 0.0;

    aperture = 0;
    next     = 0;
}
//------------------------------------------------------------------------------
