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

#ifndef PDF_Indirect_h
#define PDF_Indirect_h
//------------------------------------------------------------------------------

#include "pdf/Number.h"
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

