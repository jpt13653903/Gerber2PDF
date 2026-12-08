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

#include "pdf/Dictionary.h"
#include "pdf/Indirect.h"
#include "pdf/FontMetrics.h"
#include "pdf/Rectangle.h"
#include "pdf/FontFile.h"
//------------------------------------------------------------------------------

namespace pdf {
    class FontDescriptor : public Indirect{
        private:
            Dictionary dictionary;

            Name      type;
            Name      font_name;
            Number    flags;
            Rectangle font_bbox;
            Number    italic_angle;
            Number    ascent;
            Number    descent;
            Number    cap_height; // M Height
            Number    x_height;
            Number    stem_v;

        public:
            FontDescriptor();

            FontFile font_file;

            void load_metrics(FontMetrics* metrics);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

