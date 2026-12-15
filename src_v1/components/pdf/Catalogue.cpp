/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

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
