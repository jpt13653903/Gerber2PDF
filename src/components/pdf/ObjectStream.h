/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_ObjectStream_h
#define pdf_ObjectStream_h
//------------------------------------------------------------------------------

#include <string>

#include "pdf/objects/Indirect.h"
#include "pdf/objects/Integer.h"
#include "pdf/objects/Name.h"
#include "pdf/objects/Stream.h"
//------------------------------------------------------------------------------

namespace pdf{
    class ObjectStream: public objects::Stream{
        private: // Members
            objects::Name    type;
            objects::Integer count;
            objects::Integer first;

            std::string table;
            std::string buffer;
        //----------------------------------------------------------------------

        public: // Methods
            ObjectStream();

            // Returns the index within the stream
            int add(const objects::Indirect& object);

            std::string gen_output(int reference);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

