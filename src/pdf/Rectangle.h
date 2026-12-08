//==============================================================================
// Copyright (C) John-Philip Taylor
// jpt13653903@gmail.com
//
// This file is part of a library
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

#ifndef PDF_Rectangle_h
#define PDF_Rectangle_h
//------------------------------------------------------------------------------

#include <math.h>
//------------------------------------------------------------------------------

#include "pdf/Array.h"
#include "pdf/Number.h"
//------------------------------------------------------------------------------

namespace pdf {
    class Rectangle : public Array{
        public: // Read-only
            Number left;
            Number right;
            Number top;
            Number bottom;

        public: // Functions
            Rectangle();

            void set_a4();
            void set_a4_landscape();
            void set_mm(double left, double bottom, double right, double top);
            void set   (double left, double bottom, double right, double top);

            bool has_area();
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

