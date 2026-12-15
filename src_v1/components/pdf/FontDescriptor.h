/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_FontDescriptor_h
#define pdf_FontDescriptor_h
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

