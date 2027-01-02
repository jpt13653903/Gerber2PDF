/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef Pdf_h
#define Pdf_h
//------------------------------------------------------------------------------

#include <memory>
#include <string>

#include "pdf/objects/Indirect.h"

#include "pdf/structs/OptionalContent.h"
#include "pdf/structs/OptionalGroup.h"

#include "pdf/Catalogue.h"
#include "pdf/Metadata.h"
#include "pdf/ObjectStream.h"
#include "pdf/Outlines.h"
#include "pdf/Pages.h"
#include "pdf/XRef.h"
//------------------------------------------------------------------------------

class Pdf{
    private: // Types
    //--------------------------------------------------------------------------

    private: // State
        std::vector<std::unique_ptr<pdf::objects::Indirect>> indirect_list;
        std::vector<std::unique_ptr<pdf::structs::OptionalGroup>> optional_groups;

        pdf::structs::OptionalContent optional_content;
        pdf::Metadata                 metadata;
        pdf::Outlines                 outlines;
        pdf::Pages                    pages;
        pdf::Catalogue                catalogue;
        pdf::ObjectStream             object_stream;
        pdf::XRef                     xref;
    //--------------------------------------------------------------------------

    public: // Methods
        Pdf();
       ~Pdf();

        void set_title   (const std::string& value);
        void set_author  (const std::string& value);
        void set_subject (const std::string& value);
        void set_keywords(const std::string& value);

        const pdf::objects::Indirect& new_indirect(const pdf::objects::Object& object);
        pdf::Page&                    new_page    (const std::string& name);
        const pdf::objects::Indirect& new_optional(const std::string& name);

        bool write_pdf(const std::string& filename);
};
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

