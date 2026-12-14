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

