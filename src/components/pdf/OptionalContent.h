/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_OptionalContent_h
#define pdf_OptionalContent_h
//------------------------------------------------------------------------------

#include <string>

#include "pdf/objects/Array.h"
#include "pdf/objects/Dictionary.h"
#include "pdf/objects/Indirect.h"
#include "pdf/objects/String.h"
//------------------------------------------------------------------------------

namespace pdf{
    class OptionalContent: public objects::Dictionary{
        private: // Members
            objects::String name;
            objects::Array  groups;
            objects::Array  order;

            objects::Dictionary configuration;
            objects::Name       base_state;
        //----------------------------------------------------------------------

        public: // Methods
            OptionalContent(const std::string& name);

            void add_entry(const objects::Indirect& metadata);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

