/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef Drill_h
#define Drill_h
//------------------------------------------------------------------------------

#include "Source.h"
#include "drill/Parser.h"
#include "drill/Processor.h"
//------------------------------------------------------------------------------

class Drill: public Source{
    private:
        drill::Processor processor;
        drill::Parser    parser;
    //--------------------------------------------------------------------------

    public: // Methods
        Drill(const uint8_t* buffer);
        virtual ~Drill();

        bool parse() override;
};
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

