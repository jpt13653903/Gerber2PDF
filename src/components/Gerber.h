/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef Gerber_h
#define Gerber_h
//------------------------------------------------------------------------------

#include "Source.h"
#include "gerber/Parser.h"
#include "gerber/Processor.h"
//------------------------------------------------------------------------------

class Gerber: public Source{
    private:
        gerber::Processor processor;
        gerber::Parser    parser;
    //--------------------------------------------------------------------------

    public: // Methods
        Gerber(bool enable_deprication_warnings, const uint8_t* buffer);
        virtual ~Gerber();

        bool parse() override;
};
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

