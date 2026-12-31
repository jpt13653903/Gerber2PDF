/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "pdf/objects/Integer.h"
using namespace pdf::objects;
//------------------------------------------------------------------------------

using std::string;
//------------------------------------------------------------------------------

Integer::Integer() { }
Integer::Integer(int64_t value) { this->value = value; }
//------------------------------------------------------------------------------

string Integer::stringify() const
{
    return std::to_string(value);
}
//------------------------------------------------------------------------------

