/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_Annotation_h
#define pdf_Annotation_h
//------------------------------------------------------------------------------

#include "pdf/Dictionary.h"
#include "pdf/Rectangle.h"
#include "pdf/Name.h"
//------------------------------------------------------------------------------

namespace pdf {
    class Annotation : public Dictionary{
        protected:
            Name type;
            Name subtype;

            virtual void update();

        public:
            Annotation();

            Rectangle rect;
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

