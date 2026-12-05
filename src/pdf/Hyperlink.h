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

#include "Page.h"
#include "Dest.h"
#include "pdf/String.h"
#include "Annotation.h"
//------------------------------------------------------------------------------

namespace pdf {
    class Hyperlink : public Annotation{
        private:
            Dest       dest;
            Dictionary action;
            Array      border;

            Number zero; // The number Zero, used in Border

            // Members of Action
            Name   uriSubtype;
            String uri;

            virtual void update();

        public:
            Hyperlink();

            Number borderWidth;

            // All length units are in mm
            void destFit  (Page* page);
            void destFitB (Page* page);
            void destFitH (Page* page, double top );
            void destFitV (Page* page, double left);
            void destFitBH(Page* page, double top );
            void destFitBV(Page* page, double left);
            void destXYZ  (Page* page, double left , double top, double zoom);
            void destFitR (Page* page, double left , double bottom,
                                                                        double right, double top);

            void destURI(const char* uri); // External Web Link
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

