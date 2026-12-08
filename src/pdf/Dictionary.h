//==============================================================================
// Copyright (C) John-Philip Taylor
// jpt13653903@gmail.com
//
// This file is part of a library
//
// This file is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <http://www.gnu.org/licenses/>
//==============================================================================

#ifndef PDF_Dictionary_h
#define PDF_Dictionary_h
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

