/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_Type1Font_h
#define pdf_Type1Font_h
//------------------------------------------------------------------------------

#include "pdf/Font.h"
#include "pdf/FontDescriptor.h"
//------------------------------------------------------------------------------

namespace pdf {
    class Type1Font : public Font{
        private:
            Number first_char;
            Number last_char;
            Array  widths_array;

            Number* the_widths;

            void set_widths();

        public:
            Type1Font(const char* name);
           ~Type1Font();

            // These are handled by PDF::AddType1Font and should not be used directly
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

