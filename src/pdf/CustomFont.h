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

#ifndef PDF_CustomFont_h
#define PDF_CustomFont_h
//------------------------------------------------------------------------------

#include "pdf/Font.h"
#include "pdf/FontDescriptor.h"
//------------------------------------------------------------------------------

namespace pdf {
    class CustomFont : public Font{
        private:
            Number first_char;
            Number last_char;
            Array  widths_array;

            Number* the_widths;

            void set_widths();

        public:
            CustomFont(const char* name);
           ~CustomFont();

            // Use PDF::AddCustomFont() to add the indirects
            Indirect       widths;
            FontDescriptor font_descriptor;

            // - Loads a font program into the FontProgram stream, as well as loading the
            //   font metrics into Metrics.  Automatically deflates the font file.
            // - Do not add the file extension to the filename
            void load_font(const char* file_name);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

