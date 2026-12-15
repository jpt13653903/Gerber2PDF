/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_Pages_h
#define pdf_Pages_h
//------------------------------------------------------------------------------

#include "pdf/Number.h"
#include "pdf/Resources.h"
#include "pdf/Name.h"
#include "pdf/Rectangle.h"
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

