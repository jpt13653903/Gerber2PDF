/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef PDF_h
#define PDF_h
//------------------------------------------------------------------------------

#include "toolbox/File.h"

#include "pdf/Catalogue.h"
#include "pdf/Type1Font.h"
#include "pdf/Type3Font.h"
#include "pdf/String.h"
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

        toolbox::File file;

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

