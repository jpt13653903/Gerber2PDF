/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "pdf/Catalogue.h"
using namespace pdf;
//------------------------------------------------------------------------------

using std::string;
//------------------------------------------------------------------------------

#include "pdf/objects/Name.h"

using pdf::objects::Indirect;
//------------------------------------------------------------------------------

Catalogue::Catalogue(const OptionalContent& optional_content):
    type("Catalogue"),
    page_mode("UseNone")
{
    (*this)["Type"]         = &type;
    (*this)["PageMode"]     = &page_mode;
}
//------------------------------------------------------------------------------

void Catalogue::set_metadata(const Indirect& metadata)
{
    (*this)["Metadata"] = &metadata;
}
//------------------------------------------------------------------------------

void Catalogue::set_pages(const Indirect& pages)
{
    (*this)["Pages"] = &pages;
}
//------------------------------------------------------------------------------

void Catalogue::set_open_fit(const objects::Indirect& page)
{
    open_view.value = "Fit";

    open_action.items.clear();
    open_action.items.push_back(&page);
    open_action.items.push_back(&open_view);

    (*this)["OpenAction"] = &open_action;
}
//------------------------------------------------------------------------------

void Catalogue::set_outlines(const Indirect& outlines)
{
    (*this)["Outlines"] = &outlines;
    page_mode.value = "UseOutlines";
}
//------------------------------------------------------------------------------

void Catalogue::set_optional_content(const OptionalContent&   optional_content)
{
    (*this)["OCProperties"] = &optional_content;
    // page_mode.value = "UseOC";
}
//------------------------------------------------------------------------------

