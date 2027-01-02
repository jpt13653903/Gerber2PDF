/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_structs_Resources_h
#define pdf_structs_Resources_h
//------------------------------------------------------------------------------

#include <string>

#include "pdf/objects/Array.h"
#include "pdf/objects/Dictionary.h"
#include "pdf/objects/Indirect.h"
//------------------------------------------------------------------------------

namespace pdf::structs{
    class Resources: public objects::Dictionary{
        private:
            objects::Dictionary graphics_state;
            objects::Dictionary colour_space;
            objects::Dictionary pattern;
            objects::Dictionary shading;
            objects::Dictionary x_object;
            objects::Dictionary font;
            objects::Array      proc_set;
            objects::Dictionary properties;

        public:
            Resources();

            void add_graphics_state(const std::string& name, const objects::Indirect& object);
            void add_colour_space  (const std::string& name, const objects::Indirect& object);
            void add_pattern       (const std::string& name, const objects::Indirect& object);
            void add_shading       (const std::string& name, const objects::Indirect& object);
            void add_x_object      (const std::string& name, const objects::Indirect& object);
            void add_font          (const std::string& name, const objects::Indirect& object);
            void add_proc_set      (const std::string& name, const objects::Indirect& object);
            void add_properties    (const std::string& name, const objects::Indirect& object);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

