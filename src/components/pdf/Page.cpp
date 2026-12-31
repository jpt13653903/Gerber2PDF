/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "pdf/Page.h"
using namespace pdf;
//------------------------------------------------------------------------------

Page::Page(const objects::Indirect& parent):
    type("Page"),
    left(0), bottom(0),
    right (210.0 / 25.4 * 72.0),
    top   (297.0 / 25.4 * 72.0)
{
    (*this)["Type"]      = &type;
    (*this)["Parent"]    = &parent;
    // (*this)["Group"]     = &group;
    (*this)["Resources"] = &resources;
    (*this)["MediaBox"]  = &media_box;

    media_box.items.push_back(&left);
    media_box.items.push_back(&bottom);
    media_box.items.push_back(&right);
    media_box.items.push_back(&top);
}
//------------------------------------------------------------------------------

void Page::set_contents(const objects::Indirect& contents)
{
    (*this)["Contents"] = &contents;
}
//------------------------------------------------------------------------------

