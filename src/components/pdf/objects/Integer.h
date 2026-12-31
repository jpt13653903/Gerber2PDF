/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_objects_Integer_h
#define pdf_objects_Integer_h
//------------------------------------------------------------------------------

#include <stdint.h>

#include "pdf/objects/Object.h"
//------------------------------------------------------------------------------

namespace pdf::objects{
    class Integer: public Object{
        public:
            int64_t value = 0;

        public:
            Integer();
            Integer(int64_t value);

            std::string stringify() const override;
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

