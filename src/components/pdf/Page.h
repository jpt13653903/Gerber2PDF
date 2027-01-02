/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_Page_h
#define pdf_Page_h
//------------------------------------------------------------------------------

#include "pdf/objects/Dictionary.h"
#include "pdf/objects/Indirect.h"
#include "pdf/objects/Name.h"

#include "pdf/structs/Rectangle.h"
#include "pdf/structs/Resources.h"
#include "pdf/structs/TransparencyGroup.h"
//------------------------------------------------------------------------------

namespace pdf{
    class Page: public objects::Dictionary{
        private:
            objects::Name              type;
            structs::Rectangle         media_box;
            structs::TransparencyGroup group;

            bool contents_is_stream = false;
            objects::Array contents;

        public:
            structs::Resources resources;

        public:
            Page(const objects::Indirect& parent);

            void set_contents(const objects::Indirect& contents);
            void add_contents(const objects::Indirect& contents);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

