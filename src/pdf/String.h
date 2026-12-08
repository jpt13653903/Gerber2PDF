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

// A variable length array that manages its own memory

#ifndef PDF_String_h
#define PDF_String_h
//------------------------------------------------------------------------------

#include "pdf/Object.h"
#include "toolbox/Unicode.h"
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

