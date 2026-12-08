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

#ifndef PDF_Name_h
#define PDF_Name_h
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

