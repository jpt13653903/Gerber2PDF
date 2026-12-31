/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_objects_Name_h
#define pdf_objects_Name_h
//------------------------------------------------------------------------------

#include "pdf/objects/Object.h"
//------------------------------------------------------------------------------

namespace pdf::objects{
    class Name: public Object{
        public:
            std::string value;

        public:
            Name();
            Name(const std::string& value);

            std::string stringify() const override;
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

