/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "Gerber.h"
//------------------------------------------------------------------------------

Gerber::Gerber(
    bool enable_deprication_warnings,
    const uint8_t* buffer
):
    processor(enable_deprication_warnings, &image),
    parser(enable_deprication_warnings, buffer, &processor)
{
}
//------------------------------------------------------------------------------

Gerber::~Gerber()
{
}
//------------------------------------------------------------------------------

bool Gerber::parse()
{
    bool result = parser.parse();
    // TODO: Extract the name from IN or LN
    return result;
}
//------------------------------------------------------------------------------
