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

#ifndef PDF_Image_h
#define PDF_Image_h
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

