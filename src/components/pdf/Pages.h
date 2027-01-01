/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_Pages_h
#define pdf_Pages_h
//------------------------------------------------------------------------------

#include <memory>
#include <vector>

#include "pdf/objects/Array.h"
#include "pdf/objects/Dictionary.h"
#include "pdf/objects/Indirect.h"
#include "pdf/objects/Integer.h"
#include "pdf/objects/Name.h"

#include "pdf/Page.h"
//------------------------------------------------------------------------------

namespace pdf{
    class Pages: public objects::Dictionary{
        private: // Members
            const objects::Indirect* this_indirect;
            std::vector<std::unique_ptr<Page>> pages;

            objects::Name    type;
            objects::Array   kids;
            objects::Integer count;
        //----------------------------------------------------------------------

        public: // Methods
            Pages();
            void set_indirect(const objects::Indirect& indirect);

            Page& new_page();
            void  add_page(const objects::Indirect& page);

            int get_count();
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

