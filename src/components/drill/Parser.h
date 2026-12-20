/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef drill_Parser_h
#define drill_Parser_h
//------------------------------------------------------------------------------

#include "drill/Processor.h"
#include "toolbox/Reader.h"
//------------------------------------------------------------------------------

namespace drill {
    class Parser{
        private:
            toolbox::Reader reader;
            Processor processor;

            bool start();

        public:
            Parser(const uint8_t* buffer);
           ~Parser();

            bool parse();
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------


