/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "pdf/objects/Integer.h"
using namespace pdf::objects;
//------------------------------------------------------------------------------

using std::string;
using std::to_string;
//------------------------------------------------------------------------------

Integer::Integer()
{
    may_pack = true;
}
//------------------------------------------------------------------------------

Integer::Integer(int64_t value)
{
    may_pack    = true;
    this->value = value;
}
//------------------------------------------------------------------------------

string Integer::stringify() const
{
    return to_string(value);
}
//------------------------------------------------------------------------------

