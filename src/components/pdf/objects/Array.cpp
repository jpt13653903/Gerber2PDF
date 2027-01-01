/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "pdf/objects/Array.h"
using namespace pdf::objects;
//------------------------------------------------------------------------------

using std::string;
//------------------------------------------------------------------------------

Array::Array()
{
    may_compress = true;
}
//------------------------------------------------------------------------------

string Array::stringify() const
{
    string result = "[";
    bool is_first = true;
    for(const auto& item: items){
        if(!is_first) result += ' ';
        is_first = false;
        result += item->stringify();
    }
    result += ']';

    return result;
}
//------------------------------------------------------------------------------

