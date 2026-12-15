/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_Opaque_h
#define pdf_Opaque_h
//------------------------------------------------------------------------------

#include "pdf/Indirect.h"
#include "pdf/Dictionary.h"
#include "pdf/Number.h"
//------------------------------------------------------------------------------

// Remember to add this to the pdf indirect list and the resource of the page
// or form in which it is used
namespace pdf {
    class Opaque : public Indirect{
        private:
            Dictionary dictionary;

            Number current_stroke_alpha;
            Number current_fill_alpha;

        public:
            Name name; // Do not use the name directly

            Opaque(const char* name);

            void opacity(double opacity);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

