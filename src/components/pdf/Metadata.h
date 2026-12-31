/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_Metadata_h
#define pdf_Metadata_h
//------------------------------------------------------------------------------

#include <string>

#include "pdf/objects/Name.h"
#include "pdf/objects/Stream.h"
//------------------------------------------------------------------------------

namespace pdf{
    class Metadata: public objects::Stream{
        private: // Members
            objects::Name type;
            objects::Name subtype;

        public: // Members
            std::string title;
            std::string author;
            std::string description;
            std::string keywords;
        //----------------------------------------------------------------------

        public: // Methods
            Metadata();

            // Call this after updating the public members
            void update();
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

