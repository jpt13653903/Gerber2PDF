/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "pdf/objects/Stream.h"
using namespace pdf::objects;
//------------------------------------------------------------------------------

#include <memory>

#include "pdf/objects/Integer.h"

using std::string;
using std::make_unique;
//------------------------------------------------------------------------------

Stream::Stream()
{
}
//------------------------------------------------------------------------------

string Stream::stringify() const
{
    parameters["Length"] = make_unique<Integer>(stream.size());

    string result = parameters.stringify();
    result += "\nstream\n";
    result += stream;
    result += "\nendstream\n";

    return result;
}
//------------------------------------------------------------------------------

