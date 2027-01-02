/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "pdf/structs/OptionalGroup.h"
using namespace pdf::structs;
//------------------------------------------------------------------------------

using std::string;
//------------------------------------------------------------------------------

OptionalGroup::OptionalGroup(const string& name):
    type("OCG"),
    name(name)
{
    (*this)["Type"] = &type;
    (*this)["Name"] = &this->name;
}
//------------------------------------------------------------------------------

