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

#ifndef PDF_PNG_h
#define PDF_PNG_h
//------------------------------------------------------------------------------

#include "pdf/Image.h"
#include "toolbox/FileWrapper.h"
#include "toolbox/fancy_print_macros.h"
//------------------------------------------------------------------------------

// Image XObject
namespace pdf {
    class PNG : public Image {
        private:
            Dictionary decode_parms;
            Number     predictor;
            Number     colours;
            bool       interpolate_image;

            void update();
            void remove_alpha();
            void decode(const unsigned char* buffer, unsigned length);

        public:
            PNG(const char* name);

            void set_interpolate(bool interpolate);

            bool load_from_file(const char* filename);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

