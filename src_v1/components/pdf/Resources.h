/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_Resources_h
#define pdf_Resources_h
//------------------------------------------------------------------------------

#include "pdf/Font.h"
#include "pdf/Image.h"
#include "pdf/Opaque.h"
#include "pdf/Dictionary.h"
//------------------------------------------------------------------------------

namespace pdf {
    class Form;

    class Resources : public Dictionary{
        private:
            Dictionary fonts;
            Dictionary x_objects;
            Dictionary ext_gstate;

            void update();

        public:
            Resources();

            void add_font  (Font*   font);
            void add_form  (Form*   form);
            void add_image (Image*  image);
            void add_opaque(Opaque* opaque);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

