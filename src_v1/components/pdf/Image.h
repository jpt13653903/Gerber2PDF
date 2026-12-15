/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_Image_h
#define pdf_Image_h
//------------------------------------------------------------------------------

#include "pdf/Stream.h"
#include "pdf/Bool.h"
//------------------------------------------------------------------------------

// Image XObject
namespace pdf {
    class Image : public Stream{
        public:

        protected:
            Name   type;
            Name   subtype;
            Name   colour_space;
            Number bits_per_colour;
            Bool   interpolate;

        protected:
            virtual void update();

        public:
            Image(const char* name);

            Number width;     // Pixels
            Number height;    // Pixels
            double width_mm;  // Millimetres
            double height_mm; // Millimetres
            Name   name;
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

