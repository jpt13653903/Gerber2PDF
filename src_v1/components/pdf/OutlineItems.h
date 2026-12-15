/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_OutlineItems_h
#define pdf_OutlineItems_h
//------------------------------------------------------------------------------

#include "pdf/Outlines.h"
#include "pdf/Dest.h"
#include "pdf/Page.h"
#include "pdf/String.h"
//------------------------------------------------------------------------------

namespace pdf {
    class Outlines;

    class OutlineItems : public Outlines{
        private:
            // Members of Dictionary:
            //  Outlines::next;
            //  Outlines::prev;
            //  Outlines::first;
            //  Outlines::last;
            //  Outlines::parent;
            //  Outlines::count; -> Number of children, negative it they are closed
            Dest          dest;
            Array         colour_array;
            Number        font_flags;

            // Members of Colour:
            Number red;
            Number green;
            Number blue;

            void update();

        public:
            OutlineItems();

            String title;

            void colour(double red, double green, double blue);
            void bold  ();
            void italic();

            // All length units are in mm
            void dest_fit   (Page* page);
            void dest_fit_b (Page* page);
            void dest_fit_h (Page* page, double top );
            void dest_fit_v (Page* page, double left);
            void dest_fit_bh(Page* page, double top );
            void dest_fit_bv(Page* page, double left);
            void dest_xyz   (Page* page, double left , double top, double zoom);
            void dest_fit_r (Page* page, double left , double bottom,
                                                                        double right, double top);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

