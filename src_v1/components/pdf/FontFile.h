/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_FontFile_h
#define pdf_FontFile_h
//------------------------------------------------------------------------------

#include "pdf/Stream.h"
//------------------------------------------------------------------------------

namespace pdf {
    class FontFile : public Stream{
        private:
            Number length1;
            Number length2;
            Number length3;

            void update();

            bool starts(const char* s1, const char* s2); // does s1 start with s2?
            void calculate_lengths(char* buffer, int length);

        public:
            FontFile();

            // Load a PFB file
            bool load_pfb(const char* file_name);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

