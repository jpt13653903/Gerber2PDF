/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_structs_OptionalGroup_h
#define pdf_structs_OptionalGroup_h
//------------------------------------------------------------------------------

#include <string>

#include "pdf/objects/Dictionary.h"
#include "pdf/objects/String.h"
//------------------------------------------------------------------------------

namespace pdf::structs{
    class OptionalGroup: public objects::Dictionary{
        private: // Members
            objects::Name   type;
            objects::String name;
        //----------------------------------------------------------------------

        public: // Methods
            OptionalGroup(const std::string& name);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

