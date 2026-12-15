/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
--------------------------------------------------------------------------------

To use a hyperlink, add it to a page using Page::AddAnnotation
------------------------------------------------------------------------------*/

#ifndef pdf_Hyperlink_h
#define pdf_Hyperlink_h
//------------------------------------------------------------------------------

#include "pdf/Page.h"
#include "pdf/Dest.h"
#include "pdf/String.h"
#include "pdf/Annotation.h"
//------------------------------------------------------------------------------

namespace pdf {
    class Hyperlink : public Annotation{
        private:
            Dest       dest;
            Dictionary action;
            Array      border;

            Number zero; // The number Zero, used in Border

            // Members of Action
            Name   uri_subtype;
            String uri;

            virtual void update();

        public:
            Hyperlink();

            Number border_width;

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

            void dest_uri(const char* uri); // External Web Link
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

