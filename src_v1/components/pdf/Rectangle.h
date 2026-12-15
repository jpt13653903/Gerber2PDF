/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_Rectangle_h
#define pdf_Rectangle_h
//------------------------------------------------------------------------------

#include <math.h>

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

