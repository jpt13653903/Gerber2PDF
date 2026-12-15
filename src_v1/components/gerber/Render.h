/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef gerber_Render_h
#define gerber_Render_h
//------------------------------------------------------------------------------

#include "gerber/Enums.h"
//------------------------------------------------------------------------------

// Unless specified otherwise, render counter-clockwise
//------------------------------------------------------------------------------

namespace gerber {
    class Aperture;

    class Render {
    public:
        Render();

        Command command;

        double X, Y, W, H, A; // W and H used for D, Dx and Dy; A in degrees
        struct{
            double X, Y;
        } end;

        Aperture* aperture; // Used for gcApertureSelect
        Render*   next; // Points to the next render command
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

