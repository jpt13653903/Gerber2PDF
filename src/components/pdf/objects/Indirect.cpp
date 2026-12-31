/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "pdf/objects/Indirect.h"
using namespace pdf::objects;
//------------------------------------------------------------------------------

using std::string;
using std::to_string;
//------------------------------------------------------------------------------

Indirect::Indirect(int reference, const Object* object)
{
    this->reference = reference;
    this->object    = object;
}
//------------------------------------------------------------------------------

string Indirect::stringify() const
{
    return to_string(reference) + " 0 R";
}
//------------------------------------------------------------------------------

string Indirect::get_body() const
{
    string result = to_string(reference) + " 0 obj\n";
    result += object->stringify();
    result += "\nendobj\n";

    return result;
}
//------------------------------------------------------------------------------

