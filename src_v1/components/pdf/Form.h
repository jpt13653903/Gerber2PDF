/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_Form_h
#define pdf_Form_h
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

