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

#ifndef PDF_H
#define PDF_H
//------------------------------------------------------------------------------

#include "toolbox/FileWrapper.h"
#include "toolbox/fancy_print_macros.h"

#include "pdf/Array.h"
#include "pdf/Bool.h"
#include "pdf/Catalogue.h"
#include "pdf/Dictionary.h"
#include "pdf/Font.h"
#include "pdf/Type1Font.h"
#include "pdf/Type3Font.h"
#include "pdf/JPEG.h"
#include "pdf/PNG.h"
#include "pdf/Name.h"
#include "pdf/Number.h"
#include "pdf/Page.h"
#include "pdf/Pages.h"
#include "pdf/String.h"
#include "pdf/Form.h"
#include "pdf/Hyperlink.h"
#include "pdf/OutlineItems.h"

#define PDF_Version "PDF-2.0"
//------------------------------------------------------------------------------

class PDF{
    private:
        struct Element{
            pdf::Indirect* object;
            unsigned       offset;
            Element      * next;
        };
        Element* first;
        Element* last;

        pdf::Indirect info;

        toolbox::FileWrapper file;

    public:
        PDF();
       ~PDF();

        pdf::String title;
        pdf::String author;
        pdf::String subject;
        pdf::String keywords;
        pdf::String creator;
        pdf::String producer;
        pdf::String creation_date;

        pdf::Catalogue catalogue;

        // Adds an indirect object to the object list
        void add_indirect(pdf::Indirect* indirect);

        // Use this to add all the components of the Type1 font to the Indirect list
        void add_type1_font(pdf::Type1Font* font);

        // Define the font in full before calling this function
        void add_type3_font(pdf::Type3Font* font);

        void write_pdf    (const char * file_name);
};
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

