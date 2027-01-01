/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "pdf/Outlines.h"
using namespace pdf;
//------------------------------------------------------------------------------

using std::make_unique;

using pdf::objects::Indirect;
//------------------------------------------------------------------------------

Outlines::Outlines():
    type("Outlines")
{
    (*this)["Type"]  = &type;
    (*this)["Count"] = &count;
}
//------------------------------------------------------------------------------

Outlines::Outlines(const Indirect& parent)
{
    (*this)["Title"]  = &title;
    (*this)["Parent"] = &parent;
    (*this)["Count"]  = &count;
    (*this)["Dest"]   = &destination;

    this->parent = (Outlines*)dynamic_cast<const Outlines*>(parent.object);
}
//------------------------------------------------------------------------------

void Outlines::set_title(const std::string& title)
{
    this->title.value = title;
}
//------------------------------------------------------------------------------

void Outlines::set_indirect(const Indirect& indirect)
{
    this_indirect = &indirect;
}
//------------------------------------------------------------------------------

void Outlines::set_destination(const Indirect& page)
{
    target_view.value = "Fit";

    destination.items.clear();
    destination.items.push_back(&page);
    destination.items.push_back(&target_view);
}
//------------------------------------------------------------------------------

void Outlines::set_prev(const Indirect& indirect)
{
    (*this)["Prev"] = &indirect;
    prev = &indirect;
}
//------------------------------------------------------------------------------

void Outlines::set_next(const Indirect& indirect)
{
    (*this)["Next"] = &indirect;
    next = &indirect;
}
//------------------------------------------------------------------------------

void Outlines::set_first(const Indirect& indirect)
{
    (*this)["First"] = &indirect;
    first = &indirect;
}
//------------------------------------------------------------------------------

void Outlines::set_last(const Indirect& indirect)
{
    (*this)["Last"] = &indirect;
    last = &indirect;
}
//------------------------------------------------------------------------------

Outlines& Outlines::new_child()
{
    auto child = make_unique<Outlines>(*this_indirect);
    children.push_back(std::move(child));
    return *children.back();
}
//------------------------------------------------------------------------------

void Outlines::add_child(const Indirect& child)
{
    Outlines* the_child = (Outlines*)dynamic_cast<const Outlines*>(child.object);
    if(!the_child) return;

    the_child->set_indirect(child);

    if(count.value == 0){
        set_first(child);
    }
    if(last){
        Outlines* the_last = (Outlines*)dynamic_cast<const Outlines*>(last->object);
        if(the_last){
            the_child->set_prev(*last);
            the_last ->set_next(child);
        }
    }
    set_last(child);

    Outlines* parent = this;
    while(parent){
        if(parent->parent)
            parent->count.value--; // The children are closed
        else
            parent->count.value++; // The top-level must have a positive count
        parent = parent->parent;
    }
}
//------------------------------------------------------------------------------



