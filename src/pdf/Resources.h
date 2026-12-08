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

#ifndef PDF_Resources_h
#define PDF_Resources_h
//------------------------------------------------------------------------------

#include "pdf/Font.h"
#include "pdf/Image.h"
#include "pdf/Stream.h"
#include "pdf/Opaque.h"
#include "pdf/Dictionary.h"
//------------------------------------------------------------------------------

namespace pdf {
    class Form;

    class Resources : public Dictionary{
        private:
            Dictionary fonts;
            Dictionary x_objects;
            Dictionary ext_gstate;

            void update();

        public:
            Resources();

            void add_font  (Font*   font);
            void add_form  (Form*   form);
            void add_image (Image*  image);
            void add_opaque(Opaque* opaque);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

