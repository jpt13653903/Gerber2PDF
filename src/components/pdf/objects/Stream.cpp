/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "pdf/objects/Stream.h"
using namespace pdf::objects;
//------------------------------------------------------------------------------

using std::string;
//------------------------------------------------------------------------------

Stream::Stream()
{
}
//------------------------------------------------------------------------------

string Stream::stringify() const
{
    length.value = stream.size();

    // Place at the end of the dictionary, so that Type and Subtype is first
    parameters["Length"] = &length;

    string result = parameters.stringify();
    result += "\nstream\n";
    result += stream;
    result += "\nendstream";

    return result;
}
//------------------------------------------------------------------------------

