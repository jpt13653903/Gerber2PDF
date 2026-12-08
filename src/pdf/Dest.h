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

#ifndef PDF_Dest_h
#define PDF_Dest_h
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

