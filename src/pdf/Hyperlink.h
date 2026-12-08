//==============================================================================
// Copyright (C) John-Philip Taylor
// jpt13653903@gmail.com
//
// This file is part of a library
//
// This file is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program.  If not, see <http://www.gnu.org/licenses/>
//==============================================================================

// To use a hyperlink, add it to a page using Page::AddAnnotation
//------------------------------------------------------------------------------

#ifndef PDF_Hyperlink_h
#define PDF_Hyperlink_h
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

