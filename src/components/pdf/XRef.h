/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_XRef_h
#define pdf_XRef_h
//------------------------------------------------------------------------------

#include <string>

#include "pdf/objects/Array.h"
#include "pdf/objects/HexString.h"
#include "pdf/objects/Indirect.h"
#include "pdf/objects/Integer.h"
#include "pdf/objects/Name.h"
#include "pdf/objects/Stream.h"
//------------------------------------------------------------------------------

namespace pdf{
    class XRef: public objects::Stream{
        private: // Members
            int reference = 0;

            objects::Name      type;
            objects::Integer   size;

            objects::HexString identifier;
            objects::Array     id_array;

            objects::Integer   field1_width;
            objects::Integer   field2_width;
            objects::Integer   field3_width;
            objects::Array     field_widths;
        //----------------------------------------------------------------------

        private: // Methods
            void add_entry(int type, uint32_t field2, uint16_t field3);
        //----------------------------------------------------------------------

        public: // Methods
            XRef();

            void add_normal    (uint32_t offset);
            void add_compressed(int object_stream, int index);

            void set_root(const objects::Indirect& root);
            void set_id  (const std::string& filename);

            // Also adds itself to the end of the xref table
            std::string gen_output(uint32_t offset);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

