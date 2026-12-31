/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_objects_Array_h
#define pdf_objects_Array_h
//------------------------------------------------------------------------------

#include "pdf/objects/Object.h"
//------------------------------------------------------------------------------

#include <vector>
//------------------------------------------------------------------------------

namespace pdf::objects{
    class Array: public Object{
        public:
            std::vector<const Object*> items;

        public:
            Array();

            std::string stringify() const override;
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

