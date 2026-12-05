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

#include "Catalogue.h"
using namespace pdf;
//------------------------------------------------------------------------------

Catalogue::Catalogue(){
    object = &dictionary;
    type.set("Catalog");
    pages    = 0;
    outlines = 0;

    setPageLayout(SinglePage);
    setPageMode  (UseOutlines);

    update();
}
//------------------------------------------------------------------------------

void Catalogue::update(){
    dictionary.clear();

                  dictionary.addEntry("Type"      , &type      );
    if(pages   ){ dictionary.addEntry("Pages"     ,  pages     ); }
    if(outlines){ dictionary.addEntry("Outlines"  ,  outlines  ); }
                  dictionary.addEntry("PageMode"  , &pageMode  );
                  dictionary.addEntry("PageLayout", &pageLayout);
}
//------------------------------------------------------------------------------

void Catalogue::setPages(Pages* pages){
    Catalogue::pages = pages;
    update();
}
//------------------------------------------------------------------------------

void Catalogue::setOutlines(Outlines* outlines){
    Catalogue::outlines = outlines;
    update();
}
//------------------------------------------------------------------------------

void Catalogue::setPageLayout(PAGE_LAYOUT layout){
    switch(layout){
        case SinglePage:
            pageLayout.set("SinglePage");
            break;

        case OneColumn:
            pageLayout.set("OneColumn");
            break;

        case TwoColumnLeft:
            pageLayout.set("TwoColumnLeft");
            break;

        case TwoColumnRight:
            pageLayout.set("TwoColumnRight");
            break;

        case TwoPageLeft:
            pageLayout.set("TwoPageLeft");
            break;

        case TwoPageRight:
            pageLayout.set("TwoPageRight");
            break;

        default:
            pageLayout.set("SinglePage");
            break;

    };
}
//------------------------------------------------------------------------------

void Catalogue::setPageMode(PAGE_MODE mode){
    switch(mode){
        case UseNone:
            pageMode.set("UseNone");
            break;

        case UseOutlines:
            pageMode.set("UseOutlines");
            break;

        case UseThumbs:
            pageMode.set("UseThumbs");
            break;

        case FullScreen:
            pageMode.set("FullScreen");
            break;

        default:
            pageMode.set("UseNone");
            break;
    }
}
//------------------------------------------------------------------------------
