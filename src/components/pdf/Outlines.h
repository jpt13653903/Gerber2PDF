/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_Outlines_h
#define pdf_Outlines_h
//------------------------------------------------------------------------------

#include <memory>

#include "pdf/objects/Array.h"
#include "pdf/objects/Dictionary.h"
#include "pdf/objects/Indirect.h"
#include "pdf/objects/Integer.h"
#include "pdf/objects/Name.h"
#include "pdf/objects/String.h"
//------------------------------------------------------------------------------

namespace pdf{
    class Outlines: public objects::Dictionary{
        private: // Members
            const objects::Indirect* this_indirect;
            std::vector<std::unique_ptr<Outlines>> children;

            objects::Name    type;
            objects::String  title;
            objects::Integer count;

            objects::Name  target_view;
            objects::Array destination;

            const objects::Indirect* prev  = 0;
            const objects::Indirect* next  = 0;
            const objects::Indirect* first = 0;
            const objects::Indirect* last  = 0;

            Outlines* parent = 0;
        //----------------------------------------------------------------------

        private: // Methods

            void set_prev (const objects::Indirect& indirect);
            void set_next (const objects::Indirect& indirect);
            void set_first(const objects::Indirect& indirect);
            void set_last (const objects::Indirect& indirect);
        //----------------------------------------------------------------------

        public: // Methods
            Outlines(); // Root node
            Outlines(const objects::Indirect& parent); // Child node

            // Only call on the root object
            // add_child calls this automatically
            void set_indirect(const objects::Indirect& indirect);

            void set_title(const std::string& title);
            void set_destination(const objects::Indirect& page);

            Outlines& new_child();
            void      add_child(const objects::Indirect& child);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

