/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef gerber_Enums_h
#define gerber_Enums_h
//------------------------------------------------------------------------------

namespace gerber {
    enum class Unit{
        Inches,
        Millimeters
    };
    //--------------------------------------------------------------------------

    enum class Interpolation{
        Linear,
        Linear10X,
        Linear0_1X,
        Linear0_01X,
        ClockwiseCircular,
        CounterclockwiseCircular
    };
    //--------------------------------------------------------------------------

    enum class Exposure{
        On,
        Off,
        Flash
    };
    //--------------------------------------------------------------------------

    enum class Command{
        // Begin Path
        Rectangle,
        Circle,
        BeginLine,

        // Continue Path
        Line,
        Arc,

        // Close Path
        Close,

        // Render Path
        Stroke,
        Fill,
        Erase, // Used for "exposure off" aperture primitives

        // Other
        BeginOutline, // The aperture does not matter
        EndOutline,   // The aperture matters again
        ApertureSelect,
        Flash
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------
