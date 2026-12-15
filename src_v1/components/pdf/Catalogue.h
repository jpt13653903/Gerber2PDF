/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_Catalogue_h
#define pdf_Catalogue_h
//------------------------------------------------------------------------------

#include "pdf/Indirect.h"
#include "pdf/Dictionary.h"
#include "pdf/Pages.h"
#include "pdf/Outlines.h"
//------------------------------------------------------------------------------

namespace pdf {
    class Catalogue : public Indirect{
        public:
            enum class PageLayout{
                SinglePage,
                OneColumn,
                TwoColumnLeft,
                TwoColumnRight,
                TwoPageLeft,
                TwoPageRight
            };

            enum class PageMode{
                UseNone,
                UseOutlines,
                UseThumbs,
                FullScreen
            };

        private:
            Dictionary dictionary;
            Name       type;
            Pages*     pages;
            Outlines*  outlines;
            Name       page_layout;
            Name       page_mode;

            void update();

        public:
            Catalogue();

            void set_pages   (Pages*    pages);
            void set_outlines(Outlines* outlines);

            void set_page_layout(PageLayout layout);
            void set_page_mode  (PageMode   mode);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

