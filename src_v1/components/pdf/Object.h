/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_Object_h
#define pdf_Object_h
//------------------------------------------------------------------------------

#include <stdint.h>
//------------------------------------------------------------------------------

namespace pdf {
    class Object{
        public:
                     Object();
            virtual ~Object();

            virtual int get_length(); // Returns the minimum length of the buffer.
            virtual int get_output(char*  buffer); // Returns the string of it's contents.
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

