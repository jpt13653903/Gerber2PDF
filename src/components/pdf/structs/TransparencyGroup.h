/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_structs_TransparencyGroup_h
#define pdf_structs_TransparencyGroup_h
//------------------------------------------------------------------------------

#include "pdf/objects/Boolean.h"
#include "pdf/objects/Dictionary.h"
#include "pdf/objects/Name.h"
//------------------------------------------------------------------------------

namespace pdf::structs{
    class TransparencyGroup: public pdf::objects::Dictionary{
        public:
            enum class ColourSpace{
                Grey,
                Rgb,
                Cmyk
            };

        private:
            objects::Name    type;
            objects::Name    subtype;
            objects::Name    colour_space;
            objects::Boolean isolated;
            objects::Boolean knockout;

        public:
            TransparencyGroup(ColourSpace colour_space);

            void make_isolated();
            void make_knockout();
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

