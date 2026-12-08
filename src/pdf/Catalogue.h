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

#ifndef PDF_Catalogue_h
#define PDF_Catalogue_h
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

