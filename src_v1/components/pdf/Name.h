/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_Name_h
#define pdf_Name_h
//------------------------------------------------------------------------------

#include "pdf/Object.h"
//------------------------------------------------------------------------------

namespace pdf {
    class Name : public Object{
        private:
            unsigned char* value;

        public:
            Name();
           ~Name();

            void  set(const char* value); // Sanitises the string before assignment
            char* get();                  // Returns the sanitised string

            bool empty();
            bool equal     (const char* string); // Compares directly (no sanitisation)
            bool equivalent(const char* string); // Compares with sanitisation

            int get_length();
            int get_output(char* buffer);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

