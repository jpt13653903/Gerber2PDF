/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_graphics_TilingPattern_h
#define pdf_graphics_TilingPattern_h
//------------------------------------------------------------------------------

#include "pdf/graphics/Contents.h"

#include "pdf/objects/Integer.h"
#include "pdf/objects/Name.h"
#include "pdf/objects/Real.h"

#include "pdf/structs/Rectangle.h"
#include "pdf/structs/Resources.h"
//------------------------------------------------------------------------------

namespace pdf::graphics{
    class TilingPattern: public Contents{
        private:
            objects::Name      type;
            objects::Integer   pattern_type;
            objects::Integer   paint_type;
            objects::Integer   tiling_type;
            structs::Rectangle bounding_box;
            objects::Real      x_step;
            objects::Real      y_step;
            structs::Resources resources;

        public:
            TilingPattern(double size);
            TilingPattern(double width, double height);

            void make_checkerboard();
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

