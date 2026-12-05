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

#ifndef PDF_Type1Font_h
#define PDF_Type1Font_h
//------------------------------------------------------------------------------

#include "Font.h"
#include "FontDescriptor.h"
//------------------------------------------------------------------------------

namespace pdf {
    class Type1Font : public Font{
        private:
            Number firstChar;
            Number lastChar;
            Array  widthsArray;

            Number* theWidths;

            void setWidths();

        public:
            Type1Font(const char* name);
           ~Type1Font();

            // These are handled by PDF::AddType1Font and should not be used directly
            Indirect       widths;
            FontDescriptor fontDescriptor;

            // - Loads a font program into the FontProgram stream, as well as loading the
            //   font metrics into Metrics.  Automatically deflates the font file.
            // - Do not add the file extension to the filename
            void loadFont(const char* fileName);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

