/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_objects_Real_h
#define pdf_objects_Real_h
//------------------------------------------------------------------------------

#include "pdf/objects/Object.h"
//------------------------------------------------------------------------------

namespace pdf::objects{
    class Real: public Object{
        public:
            long double value = 0;

        public:
            Real();
            Real(long double value);

            std::string stringify() const override;
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

