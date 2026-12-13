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

#ifndef pdf_Stream_h
#define pdf_Stream_h
//------------------------------------------------------------------------------

#include "pdf/Indirect.h"
#include "pdf/Number.h"
#include "pdf/Dictionary.h"

#include "Deflate.h"
//------------------------------------------------------------------------------

namespace pdf {
    class Stream : public Indirect{
        private:
            unsigned int buffer_size;
            Deflate      zlib;

        protected:
            unsigned char* buffer;

            Dictionary  dictionary;
            Number      length;
            Name        filter;

            virtual void update();

        public:
            Stream();

            // Encode using ZLib format and sets the Filter
            void deflate();

            // Decode a ZLib Stream and clears the Filter
            void inflate();

            void add_binary   (const unsigned char* buffer, unsigned length);
            void add_line     (const          char* line);
            void add_line_front(const         char* line);

            int get_body_length();
            int get_body      (char* buffer);

            int get_size();
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

