/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef drill_Parser_h
#define drill_Parser_h
//------------------------------------------------------------------------------

#include "source/Parser.h"
#include "drill/Processor.h"
//------------------------------------------------------------------------------

namespace drill {
    class Parser: public source::Parser{
        private:
            Processor processor;

            bool start() override;

        public:
            Parser(const uint8_t* buffer);
            virtual ~Parser();

            bool parse();
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------


