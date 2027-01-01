/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "pdf/objects/String.h"
using namespace pdf::objects;
//------------------------------------------------------------------------------

using std::string;
//------------------------------------------------------------------------------

String::String()
{
    may_compress = true;
}
//------------------------------------------------------------------------------

String::String(const string& value)
{
    may_compress = true;
    this->value = value;
}
//------------------------------------------------------------------------------

string String::stringify() const
{
    string result = "(";
    for(const auto& c: value){
        switch(c){
            case '\n': result += "\\n";  break;
            case '\r': result += "\\r";  break;
            case '\t': result += "\\t";  break;
            case '\b': result += "\\b";  break;
            case '\f': result += "\\f";  break;
            case '(' : result += "\\(";  break;
            case ')' : result += "\\)";  break;
            case '\\': result += "\\\\"; break;
            default  : result += c;      break;
        }
    }
    result += ')';

    return result;
}
//------------------------------------------------------------------------------

