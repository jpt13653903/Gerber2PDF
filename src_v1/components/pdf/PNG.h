/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_PNG_h
#define pdf_PNG_h
//------------------------------------------------------------------------------

#include "pdf/Image.h"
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

