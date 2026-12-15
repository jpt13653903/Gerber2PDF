/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_Array_h
#define pdf_Array_h
//------------------------------------------------------------------------------

#include "pdf/Object.h"
//------------------------------------------------------------------------------

namespace pdf {
    class Array : public Object{
        private:
            struct Element{
                Object*  object;
                Element* next;
            };
            Element* first;
            Element* last;

            int count;

        public:
            Array();
           ~Array();

            void clear   ();
            void add     (Object* object);
            int  get_count();

            int get_length();
            int get_output(char* buffer);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

