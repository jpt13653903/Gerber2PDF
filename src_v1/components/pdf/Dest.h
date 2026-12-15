/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_Dest_h
#define pdf_Dest_h
//------------------------------------------------------------------------------

#include "pdf/Page.h"
#include "pdf/Name.h"
#include "pdf/Array.h"
#include "pdf/Number.h"
//------------------------------------------------------------------------------

namespace pdf {
    class Dest : public Array{
        private:
            Page*  page;
            Name   style; // Display Style
            Number number[4];

        public:
            void fit   (Page* page);
            void fit_b (Page* page);
            void fit_h (Page* page, double top );
            void fit_v (Page* page, double left);
            void fit_bh(Page* page, double top );
            void fit_bv(Page* page, double left);
            void xyz   (Page* page, double left , double top, double zoom);
            void fit_r (Page* page, double left , double bottom,
                                   double right, double top);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

