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

#ifndef PDF_FontDescriptor_h
#define PDF_FontDescriptor_h
//------------------------------------------------------------------------------

#include "Dictionary.h"
#include "Indirect.h"
#include "FontMetrics.h"
#include "Rectangle.h"
#include "FontFile.h"
//------------------------------------------------------------------------------

namespace pdf {
    class FontDescriptor : public Indirect{
        private:
            Dictionary dictionary;

            Name      type;
            Name      fontName;
            Number    flags;
            Rectangle fontBBox;
            Number    italicAngle;
            Number    ascent;
            Number    descent;
            Number    capHeight; // M Height
            Number    xHeight;
            Number    stemV;

        public:
            FontDescriptor();

            FontFile fontFile;

            void loadMetrics(FontMetrics* metrics);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

