/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef source_Parser_h
#define source_Parser_h
//------------------------------------------------------------------------------

#include <string>

#include "toolbox/Reader.h"
//------------------------------------------------------------------------------

namespace source {
    class Parser{
        protected:
            toolbox::Reader reader;

            void white_space();
            bool integer(    int64_t& value, int& digits);
            bool integer(        int& value);
            bool decimal(     double& value);
            bool string (std::string& value, bool is_field = false);
            bool field  (std::string& value);
            bool name   (std::string& value);

            virtual bool start() = 0;

        public:
            Parser(const char* name, const uint8_t* buffer);
            virtual ~Parser();

            bool parse();
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------


