/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_graphics_Form_h
#define pdf_graphics_Form_h
//------------------------------------------------------------------------------

#include "pdf/graphics/Contents.h"

#include "pdf/objects/Name.h"

#include "pdf/structs/Rectangle.h"
#include "pdf/structs/Resources.h"
#include "pdf/structs/TransparencyGroup.h"
//------------------------------------------------------------------------------

namespace pdf::graphics{
    class Form: public Contents{
        private:
            objects::Name              type;
            objects::Name              subtype;
            structs::Rectangle         bounding_box;
            structs::TransparencyGroup group;

        public:
            structs::Resources resources;

        public:
            Form(double width, double height);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

