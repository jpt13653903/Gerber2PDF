/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "gerber/Parser.h"
using namespace gerber;
//------------------------------------------------------------------------------

#include <memory>

#include "toolbox/File.h"
#include "toolbox/FancyPrint.h"

using std::string_view;
using std::unique_ptr;

using toolbox::File;
using toolbox::Reader;
//------------------------------------------------------------------------------

Parser::Parser()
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
}
//------------------------------------------------------------------------------

bool Parser::parse(const std::string& filename)
{
    File file;
    unique_ptr<uint8_t[]> buffer(file.read_all(filename.c_str()));
    if(!buffer){
        error("Cannot read \"%s\"", filename.c_str());
        return false;
    }
    Reader reader("Gerber", string_view((const char*)buffer.get()));
    this->reader = &reader;

    if(!start()) return false;
    return reader.has_error();
}
//------------------------------------------------------------------------------

