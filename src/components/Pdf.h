/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef Pdf_h
#define Pdf_h
//------------------------------------------------------------------------------

#include <memory>
#include <string>

#include "pdf/Catalogue.h"
#include "pdf/Metadata.h"
#include "pdf/OptionalContent.h"
#include "pdf/Outlines.h"
#include "pdf/Pages.h"
#include "pdf/XRef.h"
//------------------------------------------------------------------------------

class Pdf{
    private: // Types
    //--------------------------------------------------------------------------

    private: // State
        std::vector<std::unique_ptr<pdf::objects::Indirect>> indirect_list;

        pdf::OptionalContent optional_content;
        pdf::Metadata        metadata;
        pdf::Outlines        outlines;
        pdf::Pages           pages;
        pdf::Catalogue       catalogue;
        pdf::XRef            xref;
    //--------------------------------------------------------------------------

    public: // Methods
        Pdf();
       ~Pdf();

        const pdf::objects::Indirect& new_indirect(const pdf::objects::Object& object);
        pdf::Page& new_page(const std::string& name);

        bool write_pdf(const std::string& filename);
};
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

