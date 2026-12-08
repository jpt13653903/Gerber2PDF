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

#ifndef PDF_Annotation_h
#define PDF_Annotation_h
//------------------------------------------------------------------------------

#include "pdf/Dictionary.h"
#include "pdf/Rectangle.h"
#include "pdf/Name.h"
//------------------------------------------------------------------------------

namespace pdf {
    class Annotation : public Dictionary{
        protected:
            Name type;
            Name subtype;

            virtual void update();

        public:
            Annotation();

            Rectangle rect;
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

