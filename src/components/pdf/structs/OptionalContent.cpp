/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "pdf/structs/OptionalContent.h"
using namespace pdf::structs;
//------------------------------------------------------------------------------

using std::string;
//------------------------------------------------------------------------------

using pdf::objects::Indirect;
//------------------------------------------------------------------------------

OptionalContent::OptionalContent(const string& name):
    name(name),
    base_state("ON")
{
    (*this)["OCGs"] = &groups;
    (*this)["D"]    = &configuration;

    configuration["Name"]      = &this->name;
    configuration["Order"]     = &groups;
    configuration["BaseState"] = &base_state;
}
//------------------------------------------------------------------------------

void OptionalContent::add_entry(const Indirect& group)
{
    groups.items.push_back(&group);
}
//------------------------------------------------------------------------------

