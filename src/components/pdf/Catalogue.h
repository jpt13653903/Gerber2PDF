/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_Catalogue_h
#define pdf_Catalogue_h
//------------------------------------------------------------------------------

#include <string>

#include "pdf/objects/Dictionary.h"
#include "pdf/objects/Indirect.h"

#include "pdf/OptionalContent.h"
//------------------------------------------------------------------------------

namespace pdf{
    class Catalogue: public objects::Dictionary{
        private: // Members
            objects::Name type;
            objects::Name page_mode;
        //----------------------------------------------------------------------

        public: // Methods
            Catalogue(const OptionalContent& optional_content);

            void set_metadata        (const objects::Indirect& metadata);
            void set_pages           (const objects::Indirect& pages);
            void set_outlines        (const objects::Indirect& outlines);
            void set_optional_content(const OptionalContent&   optional_content);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

