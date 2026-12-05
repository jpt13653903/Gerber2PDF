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

#include "Indirect.h"
#include "Dictionary.h"
#include "Pages.h"
#include "Outlines.h"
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
            Name       pageLayout;
            Name       pageMode;

            void update();

        public:
            Catalogue();

            void setPages   (Pages*    pages);
            void setOutlines(Outlines* outlines);

            void setPageLayout(PageLayout layout);
            void setPageMode  (PageMode   mode);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

