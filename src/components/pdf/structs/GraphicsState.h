/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_structs_GraphicsState_h
#define pdf_structs_GraphicsState_h
//------------------------------------------------------------------------------

#include "pdf/objects/Dictionary.h"
#include "pdf/objects/Indirect.h"
#include "pdf/objects/Name.h"
#include "pdf/objects/Real.h"

#include "pdf/structs/SoftMask.h"
//------------------------------------------------------------------------------

namespace pdf::structs{
    class GraphicsState: public pdf::objects::Dictionary{
        public:
            enum class BlendMode{
                Normal,
                Multiply,
                Screen,
                Darken,
                Lighten,
                ColorDodge,
                ColorBurn,
                HardLight,
                SoftLight,
                Overlay,
                Difference,
                Exclusion
            };

        private:
            objects::Name     type;
            structs::SoftMask soft_mask;
            objects::Real     alpha;
            objects::Name     blend_mode;

        public:
            GraphicsState();

            void set_alpha(double alpha);
            void set_blend_mode(BlendMode blend_mode);

            // Pass the mask's form x-object, not a "SoftMask" object
            void set_soft_mask        (const objects::Indirect& form);
            void set_transfer_function(const objects::Indirect& function);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

