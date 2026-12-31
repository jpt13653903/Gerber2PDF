/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_Page_h
#define pdf_Page_h
//------------------------------------------------------------------------------

#include "pdf/objects/Array.h"
#include "pdf/objects/Dictionary.h"
#include "pdf/objects/Indirect.h"
#include "pdf/objects/Name.h"
#include "pdf/objects/Real.h"
//------------------------------------------------------------------------------

namespace pdf{
    class Page: public objects::Dictionary{
        private: // Members
            objects::Name       type;
            objects::Dictionary group;
            objects::Dictionary resources;
            objects::Array      media_box;

            objects::Real left;
            objects::Real bottom;
            objects::Real right;
            objects::Real top;
        //----------------------------------------------------------------------

        public: // Methods
            Page(const objects::Indirect& parent);

            void set_contents(const objects::Indirect& contents);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

