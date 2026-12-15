/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_String_h
#define pdf_String_h
//------------------------------------------------------------------------------

#include <string>

#include "pdf/Object.h"
//------------------------------------------------------------------------------

namespace pdf {
    class String : public Object{
        private:
            std::string value;

        public:
            void set(const char* string); // null-terminated
            void set(const char* string, unsigned length);
            void set(
                int year      ,
                int month  = 0,
                int day    = 0,
                int hour   = 0,
                int minute = 0,
                int second = 0
            );
            void set_unicode(const char* string); // UTF-8

            String(); // Initialise the memory to a 1-length array with null value
           ~String(); // Delete the memory

            bool empty();
            int  get_length();
            int  get_output(char* buffer);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

