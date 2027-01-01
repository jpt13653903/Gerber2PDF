/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_objects_Stream_h
#define pdf_objects_Stream_h
//------------------------------------------------------------------------------

#include <stdint.h>
#include <string>

#include "pdf/objects/Object.h"
#include "pdf/objects/Dictionary.h"
#include "pdf/objects/Integer.h"
//------------------------------------------------------------------------------

namespace pdf::objects{
    class Stream: public Object{
        private:
            mutable Integer length;
            Name filter;

        protected:
            mutable Dictionary parameters;
            std::string stream;

        public:
            Stream();

            void deflate();
            std::string stringify() const override;
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

