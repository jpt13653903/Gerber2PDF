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

#ifndef PDF_Page_h
#define PDF_Page_h
//------------------------------------------------------------------------------

#include "pdf/Rectangle.h"
#include "pdf/Indirect.h"
#include "pdf/Name.h"
#include "pdf/Number.h"
#include "pdf/Pages.h"
#include "pdf/Stream.h"
#include "pdf/Contents.h"
#include "pdf/Resources.h"
#include "pdf/Annotation.h"
//------------------------------------------------------------------------------

namespace pdf {
    class Pages;

    class Page : public Indirect{
        private:
            Dictionary dictionary;
            Name       type;
            Dictionary group;
            Pages*     parent;
            Contents*  contents_pointer;
            Array      annotations;

            // Components of Group
            Name group_subtype;
            Name group_colour_space;

        public:
            Page(bool use_cmyk = false);

            // Called by the parent upon adding this page as a child.
            // Do not call directly.
            void set_parent(Pages* parent);

            // Call Update after changing Mediabox or Resources for the first time
            Rectangle media_box;
            Resources resources;
            void update();

            // Adds an annotation (such as a hyperlink)
            void add_annotation(Annotation* annotation);

            // Leave this as external so that two or more pages can have the same contents
            // without duplicating the stream
            void contents(Contents* contents);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

