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

#ifndef PDF_Pages_h
#define PDF_Pages_h
//------------------------------------------------------------------------------

#include "pdf/Number.h"
#include "pdf/Resources.h"
#include "pdf/Name.h"
#include "pdf/Page.h"
#include "pdf/Rectangle.h"
#include "pdf/Stream.h"
//------------------------------------------------------------------------------

namespace pdf {
    class Page;

    class Pages : public Indirect{
        private:
            Dictionary dictionary;
            Name       type;
            Pages*     parent;
            Array      children;
            Number     count;

        public:
            Pages();

            // Called by the parent upon adding these pages to the parent:
            void set_parent(Pages* parent);

            // Call Update after changing Mediabox or Resources for the first time
            Rectangle media_box;
            Resources resources;
            void update();

            // Build the tree bottom-up
            void add_child(Pages* child);
            void add_child(Page*  page);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

