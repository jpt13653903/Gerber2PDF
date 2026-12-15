/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_Number_h
#define pdf_Number_h
//------------------------------------------------------------------------------

#include <math.h>
#include "pdf/Object.h"
//------------------------------------------------------------------------------

namespace pdf {
    class Number : public Object{
        private:
            int integer_part;

        public:
            Number();

            double operator= (double number);

            double value;

            int get_length();
            int get_output(char* buffer);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

