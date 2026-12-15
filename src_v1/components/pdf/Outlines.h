/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_Outlines_h
#define pdf_Outlines_h
//------------------------------------------------------------------------------

#include "pdf/Indirect.h"
#include "pdf/Dictionary.h"
#include "pdf/Number.h"
//------------------------------------------------------------------------------

namespace pdf {
    class OutlineItems;

    class Outlines : public Indirect{
        protected:
            Dictionary dictionary;

            // Members of Dictionary:
            Name          type;
            Outlines*     parent; // Used by children only
            OutlineItems* next;   // Used by children only
            OutlineItems* prev;   // Used by children only
            OutlineItems* first;
            OutlineItems* last;
            Number        count; // Number of all open items in all children

            virtual void update();

        public:
            Outlines();

            // Build the tree bottom-up
            void add_child(OutlineItems* child);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

