/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "pdf/objects/Name.h"
using namespace pdf::objects;
//------------------------------------------------------------------------------

using std::string;
//------------------------------------------------------------------------------

Name::Name()
{
    may_compress = true;
}
//------------------------------------------------------------------------------

Name::Name(const string& value)
{
    may_compress = true;
    this->value = value;
}
//------------------------------------------------------------------------------

static bool should_escape(char c)
{
    switch(c){
        case '(': case ')': case '<': case '>': case '#':
        case '[': case ']': case '{': case '}': case '/':
        case '%': return true;

        default:
            if(c < '!') return true;
            if(c > '~') return true;
    }
    return false;
}
//------------------------------------------------------------------------------

string Name::stringify() const
{
    string result = "/";
    for(const auto& c:value){
        if(should_escape(c)){
            char s[4];
            snprintf(s, 4, "#%02X", (unsigned char)c);
            result += s;
        }
        else
            result += c;
    }
    return result;
}
//------------------------------------------------------------------------------

