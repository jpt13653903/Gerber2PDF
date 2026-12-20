/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "gerber/Parser.h"
using namespace gerber;
//------------------------------------------------------------------------------

Parser::Parser(const uint8_t* buffer): reader("Gerber", (const char*)buffer)
{
}
//------------------------------------------------------------------------------

Parser::~Parser()
{
}
//------------------------------------------------------------------------------

bool Parser::start()
{
    // NOTE
    // Read the full code ('G', 'M', etc.) plus the integer that follows,
    // then switch-case with named enum (enum class)
    //
    // Follow the current parser, which is much more permissive than the
    // current standard.

    // The standard talks about a stream of commands,
    // producing a stream of graphical objects

    return true;
}
//------------------------------------------------------------------------------

bool Parser::parse()
{
    reader.reset();

    if(!start()) return false;
    return reader.has_error();
}
//------------------------------------------------------------------------------

