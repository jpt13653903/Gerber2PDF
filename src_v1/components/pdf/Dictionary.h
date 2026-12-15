/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_Dictionary_h
#define pdf_Dictionary_h
//------------------------------------------------------------------------------

#include "pdf/Object.h"
#include "pdf/Name.h"
//------------------------------------------------------------------------------

namespace pdf {
    class Dictionary : public Object{
        private:
            struct Element{
                Name     property;
                Object*  value;
                Element* next;
            };
            Element* first;
            Element* last;

            int count;

        public:
            Dictionary();
           ~Dictionary();

            bool one_line;
            int  indent;

            void clear();

            // Upon duplicate, the entry is updated with the new value
            void add_entry(const char* property, Object* value);
            int  get_count();

            int get_length();
            int get_output(char* buffer);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

