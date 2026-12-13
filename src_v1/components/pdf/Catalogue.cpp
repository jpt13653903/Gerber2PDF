//==============================================================================
// Copyright (C) John-Philip Taylor
// jpt13653903@gmail.com
//
// This file is part of a library
//
// This file is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <http://www.gnu.org/licenses/>
//==============================================================================

#include "pdf/Catalogue.h"
using namespace pdf;
//------------------------------------------------------------------------------

Catalogue::Catalogue(){
    object = &dictionary;
    type.set("Catalog");
    pages    = 0;
    outlines = 0;

    set_page_layout(PageLayout::SinglePage);
    set_page_mode  (PageMode::UseOutlines);

    update();
}
//------------------------------------------------------------------------------

void Catalogue::update(){
    dictionary.clear();

                  dictionary.add_entry("Type"      , &type       );
    if(pages   ){ dictionary.add_entry("Pages"     ,  pages      ); }
    if(outlines){ dictionary.add_entry("Outlines"  ,  outlines   ); }
                  dictionary.add_entry("PageMode"  , &page_mode  );
                  dictionary.add_entry("PageLayout", &page_layout);
}
//------------------------------------------------------------------------------

void Catalogue::set_pages(Pages* pages){
    Catalogue::pages = pages;
    update();
}
//------------------------------------------------------------------------------

void Catalogue::set_outlines(Outlines* outlines){
    Catalogue::outlines = outlines;
    update();
}
//------------------------------------------------------------------------------

void Catalogue::set_page_layout(PageLayout layout){
    switch(layout){
        case PageLayout::SinglePage:
            page_layout.set("SinglePage");
            break;

        case PageLayout::OneColumn:
            page_layout.set("OneColumn");
            break;

        case PageLayout::TwoColumnLeft:
            page_layout.set("TwoColumnLeft");
            break;

        case PageLayout::TwoColumnRight:
            page_layout.set("TwoColumnRight");
            break;

        case PageLayout::TwoPageLeft:
            page_layout.set("TwoPageLeft");
            break;

        case PageLayout::TwoPageRight:
            page_layout.set("TwoPageRight");
            break;

        default:
            page_layout.set("SinglePage");
            break;

    };
}
//------------------------------------------------------------------------------

void Catalogue::set_page_mode(PageMode mode){
    switch(mode){
        case PageMode::UseNone:
            page_mode.set("UseNone");
            break;

        case PageMode::UseOutlines:
            page_mode.set("UseOutlines");
            break;

        case PageMode::UseThumbs:
            page_mode.set("UseThumbs");
            break;

        case PageMode::FullScreen:
            page_mode.set("FullScreen");
            break;

        default:
            page_mode.set("UseNone");
            break;
    }
}
//------------------------------------------------------------------------------
