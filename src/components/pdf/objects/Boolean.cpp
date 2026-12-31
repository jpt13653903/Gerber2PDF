/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "pdf/objects/Boolean.h"
using namespace pdf::objects;
//------------------------------------------------------------------------------

using std::string;
//------------------------------------------------------------------------------

Boolean::Boolean() { }
Boolean::Boolean(bool value) { this->value = value; }
//------------------------------------------------------------------------------

string Boolean::stringify() const
{
    return value ? "true" : "false";
}
//------------------------------------------------------------------------------

