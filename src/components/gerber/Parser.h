/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef gerber_Parser_h
#define gerber_Parser_h
//------------------------------------------------------------------------------

#include <string>
#include "gerber/Processor.h"
#include "toolbox/Reader.h"
//------------------------------------------------------------------------------

namespace gerber {
    class Parser{
        private:
            toolbox::Reader* reader = 0;
            Processor processor;

            bool start();

        public:
            Parser();
           ~Parser();

            bool parse(const std::string& filename);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------


