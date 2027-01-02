/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "pdf/Page.h"
using namespace pdf;
//------------------------------------------------------------------------------

using structs::TransparencyGroup;
//------------------------------------------------------------------------------

static constexpr double mm = 72.0/25.4;
//------------------------------------------------------------------------------

Page::Page(const objects::Indirect& parent):
    type("Page"),
    media_box(210*mm, 297*mm),
    group(TransparencyGroup::ColourSpace::Rgb)
{
    (*this)["Type"]      = &type;
    (*this)["Parent"]    = &parent;
    (*this)["MediaBox"]  = &media_box;
    (*this)["Group"]     = &group;
    (*this)["Resources"] = &resources;
}
//------------------------------------------------------------------------------

void Page::set_contents(const objects::Indirect& contents)
{
    this->contents.items.clear();
    (*this)["Contents"] = &contents;
    contents_is_stream = true;
}
//------------------------------------------------------------------------------

void Page::add_contents(const objects::Indirect& contents)
{
    if(!contains("Contents")){
        set_contents(contents);
        return;
    }
    if(contents_is_stream){
        this->contents.items.push_back((*this)["Contents"]);
    }
    this->contents.items.push_back(&contents);
    (*this)["Contents"] = &this->contents;
    contents_is_stream = false;
}
//------------------------------------------------------------------------------

