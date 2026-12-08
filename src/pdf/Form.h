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

#ifndef PDF_Form_h
#define PDF_Form_h
//------------------------------------------------------------------------------

#include "pdf/Contents.h"
#include "pdf/Rectangle.h"
#include "pdf/Resources.h"
//------------------------------------------------------------------------------

// Form XObject
namespace pdf {
    class Form : public Contents{
        protected:
            Name       type;
            Name       sub_type;
            Dictionary group;

            // Components of Group
            Name group_subtype;

        public:
            Form(const char* name, bool use_cmyk = false);

            // The "Name" field is deprecated, but still required as a member of this
            // class for resources loading purposes.
            Name      name;
            Rectangle bbox;

            // Call Update after changing Resources for the first time
            Resources resources;
            virtual void update();
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

