/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_Indirect_h
#define pdf_Indirect_h
//------------------------------------------------------------------------------

#include "pdf/Object.h"
//------------------------------------------------------------------------------

namespace pdf {
    class Indirect : public Object{
        public:
            Indirect();

            unsigned reference; // Must be unique

            Object* object;

            // This returns the reference, not the body
            int get_length();
            int get_output(char* buffer);

            // This returns the body
            virtual int get_body_length();
            virtual int get_body      (char* buffer);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

