//==============================================================================
// Copyright (C) John-Philip Taylor
// jpt13653903@gmail.com
//
// This file is part of a library that conforms to the ZLib and Deflate
// standards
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

#ifndef Gerber_Enums_h
#define Gerber_Enums_h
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
