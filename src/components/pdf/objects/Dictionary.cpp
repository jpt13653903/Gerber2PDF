/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "pdf/objects/Dictionary.h"
using namespace pdf::objects;
//------------------------------------------------------------------------------

using std::string;
//------------------------------------------------------------------------------

Dictionary::Dictionary()
{
    may_pack = true;
}
//------------------------------------------------------------------------------

const Object*& Dictionary::operator[](const std::string& key)
{
    for(auto& [k, v]: entries){
        if(k.value == key) return v;
    }
    entries.push_back({Name(key), nullptr});
    return entries.back().second;
}
//------------------------------------------------------------------------------

bool Dictionary::contains(const std::string& key) const
{
    for(const auto& [k, v]: entries){
        if(k.value == key) return true;
    }
    return false;
}
//------------------------------------------------------------------------------

string Dictionary::stringify() const
{
    string result = "<<";
    result += oneline ? ' ' : '\n';
    for(const auto& [key, value]: entries){
        if(value){
            result += key.stringify();
            result += ' ';
            result += value->stringify();
            result += oneline ? ' ' : '\n';
        }
    }
    result += ">>";

    return result;
}
//------------------------------------------------------------------------------

