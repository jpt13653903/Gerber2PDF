/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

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

            void add_binary    (const unsigned char* buffer, unsigned length);
            void add_line      (const          char* line);
            void add_line_front(const          char* line);

            int get_body_length();
            int get_body       (char* buffer);

            int get_size();
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

