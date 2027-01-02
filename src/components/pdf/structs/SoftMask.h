/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_structs_SoftMask_h
#define pdf_structs_SoftMask_h
//------------------------------------------------------------------------------

#include "pdf/objects/Array.h"
#include "pdf/objects/Dictionary.h"
#include "pdf/objects/Indirect.h"
#include "pdf/objects/Integer.h"
#include "pdf/objects/Name.h"
//------------------------------------------------------------------------------

namespace pdf::structs{
    class SoftMask: public pdf::objects::Dictionary{
        private:
            objects::Name    type;
            objects::Name    subtype;

            objects::Integer colour;
            objects::Array   backdrop;

        public:
            SoftMask();

            void set_form             (const objects::Indirect& form);
            void set_transfer_function(const objects::Indirect& function);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

