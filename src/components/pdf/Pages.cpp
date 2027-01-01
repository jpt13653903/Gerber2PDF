/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "pdf/Pages.h"
using namespace pdf;
//------------------------------------------------------------------------------

using std::make_unique;

using pdf::objects::Indirect;
//------------------------------------------------------------------------------

Pages::Pages():
    type("Pages")
{
    (*this)["Type"]  = &type;
    (*this)["Kids"]  = &kids;
    (*this)["Count"] = &count;
}
//------------------------------------------------------------------------------

void Pages::set_indirect(const Indirect& indirect)
{
    this_indirect = &indirect;
}
//------------------------------------------------------------------------------

Page& Pages::new_page()
{
    auto page = make_unique<Page>(*this_indirect);
    pages.push_back(std::move(page));
    return *pages.back();
}
//------------------------------------------------------------------------------

void Pages::add_page(const objects::Indirect& page)
{
    kids.items.push_back(&page);
    count.value++;
}
//------------------------------------------------------------------------------

int Pages::get_count()
{
    return count.value;
}
//------------------------------------------------------------------------------

