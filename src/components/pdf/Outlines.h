/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_Outlines_h
#define pdf_Outlines_h
//------------------------------------------------------------------------------

#include "pdf/objects/Dictionary.h"
#include "pdf/objects/Name.h"
//------------------------------------------------------------------------------

namespace pdf{
    class Outlines: public objects::Dictionary{
        private: // Members
            objects::Name type;
        //----------------------------------------------------------------------

        public: // Methods
            Outlines();
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

