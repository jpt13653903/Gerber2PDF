/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_JPEG_h
#define pdf_JPEG_h
//------------------------------------------------------------------------------

#include "pdf/Image.h"
//------------------------------------------------------------------------------

namespace pdf {
    // Image XObject
    class JPEG : public Image{
        private:
            void update();
            void get_sizes(const unsigned char* buffer, unsigned length);

        public:
            JPEG(const char* name);

            bool load_from_file(const char* filename);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

