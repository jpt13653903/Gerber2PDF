/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_objects_Object_h
#define pdf_objects_Object_h
//------------------------------------------------------------------------------

#include <string>
//------------------------------------------------------------------------------

namespace pdf::objects{
    class Object{
        public:
            bool may_pack    = false;
            bool may_deflate = false;

        public:
            Object();
            virtual ~Object();

            virtual std::string stringify() const = 0;
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

