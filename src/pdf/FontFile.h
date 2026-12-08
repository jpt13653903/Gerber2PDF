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

#ifndef PDF_FontFile_h
#define PDF_FontFile_h
//------------------------------------------------------------------------------

#include "pdf/Stream.h"
#include "toolbox/FileWrapper.h"
#include "toolbox/fancy_print_macros.h"
//------------------------------------------------------------------------------

namespace pdf {
    class FontFile : public Stream{
        private:
            Number length1;
            Number length2;
            Number length3;

            void update();

            bool starts(const char* s1, const char* s2); // does s1 start with s2?
            void calculate_lengths(char* buffer, int length);

        public:
            FontFile();

            // Load a PFB file
            bool load_pfb(const char* file_name);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

