/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_structs_Rectangle_h
#define pdf_structs_Rectangle_h
//------------------------------------------------------------------------------

#include "pdf/objects/Array.h"
#include "pdf/objects/Real.h"
//------------------------------------------------------------------------------

namespace pdf::structs{
    class Rectangle: public objects::Array{
        public:
            objects::Real left;
            objects::Real bottom;
            objects::Real right;
            objects::Real top;

        public:
            Rectangle();
            Rectangle(double width, double height);
            Rectangle(double left, double bottom, double right, double top);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

