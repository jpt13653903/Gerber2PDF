/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef gerber_Parser_h
#define gerber_Parser_h
//------------------------------------------------------------------------------

#include "gerber/Processor.h"
#include "toolbox/Reader.h"
//------------------------------------------------------------------------------

namespace gerber {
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


