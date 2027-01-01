/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "pdf/objects/HexString.h"
using namespace pdf::objects;
//------------------------------------------------------------------------------

using std::string;
//------------------------------------------------------------------------------

HexString::HexString()
{
    may_compress = true;
}
//------------------------------------------------------------------------------

HexString::HexString(const string& value)
{
    may_compress = true;
    this->value = value;
}
//------------------------------------------------------------------------------

string HexString::stringify() const
{
    static constexpr char hex[] = "0123456789ABCDEF";

    string result = "<";
    for(const auto& c: value){
        const uint8_t byte = c;
        result += hex[byte >> 4];
        result += hex[byte & 0xF];
    }
    result += '>';

    return result;
}
//------------------------------------------------------------------------------

