/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_objects_Indirect_h
#define pdf_objects_Indirect_h
//------------------------------------------------------------------------------

#include "pdf/objects/Object.h"
//------------------------------------------------------------------------------

namespace pdf::objects{
    class Indirect: public Object{
        private:
            int           reference;
            const Object* object;

        public:
            // NOTE: This class does not own the object
            Indirect(int reference, const Object* object);

            // Returns only the reference string (e.g. "12 0 R")
            std::string stringify() const override;

            // Returns the full object string as it would appear in the PDF
            std::string get_body() const;
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

