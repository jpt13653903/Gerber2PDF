/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_objects_Dictionary_h
#define pdf_objects_Dictionary_h
//------------------------------------------------------------------------------

#include "pdf/objects/Object.h"
//------------------------------------------------------------------------------

#include "pdf/objects/Name.h"

#include <utility>
#include <vector>
//------------------------------------------------------------------------------

namespace pdf::objects{
    class Dictionary: public Object{
        private:
            std::vector<std::pair<const Name, const Object*>> entries;

        public:
            bool oneline = false;

        public:
            Dictionary();

            // NOTE: Use immediately, otherwise the reference could be dangling
            const Object*& operator[](const std::string& key);
            bool contains(const std::string& key) const;

            std::string stringify() const override;
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

