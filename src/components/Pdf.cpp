/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "Pdf.h"
//------------------------------------------------------------------------------

#include <memory>

using std::string;
using std::to_string;
using std::make_unique;
//------------------------------------------------------------------------------

#include "toolbox/File.h"
#include "toolbox/FancyPrint.h"

using toolbox::File;
//------------------------------------------------------------------------------

#include "pdf/objects/Object.h"
#include "pdf/objects/Indirect.h"

using pdf::objects::Object;
using pdf::objects::Indirect;

using pdf::Page;
//------------------------------------------------------------------------------

Pdf::Pdf():
    optional_content("Layers"),
    catalogue(optional_content)
{
    xref.set_root(new_indirect(catalogue));

    catalogue.set_metadata(new_indirect(metadata));

    auto& pages_indirect = new_indirect(pages);
    catalogue.set_pages(pages_indirect);
    pages.set_indirect (pages_indirect);

    // TODO auto& outlines_indirect = new_indirect(outlines);
    // catalogue.set_outlines(outlines_indirect);
    // outlines.set_indirect (outlines_indirect);

    // TODO catalogue.set_optional_content(optional_content);
}
//------------------------------------------------------------------------------

Pdf::~Pdf()
{
}
//------------------------------------------------------------------------------

void Pdf::set_title(const std::string& value)
{
    metadata.title = value;
}
//------------------------------------------------------------------------------

void Pdf::set_author(const std::string& value)
{
    metadata.author = value;
}
//------------------------------------------------------------------------------

void Pdf::set_subject(const std::string& value)
{
    metadata.description = value;
}
//------------------------------------------------------------------------------

void Pdf::set_keywords(const std::string& value)
{
    metadata.keywords = value;
}
//------------------------------------------------------------------------------

const Indirect& Pdf::new_indirect(const Object& object)
{
    indirect_list.push_back(make_unique<Indirect>(indirect_list.size()+1, &object));
    return *indirect_list.back();
}
//------------------------------------------------------------------------------

Page& Pdf::new_page(const string& name)
{
    info("New PDF page: \"%s\"", name.c_str());

    auto& page = pages.new_page();
    pages.add_page(new_indirect(page));
    return page;
}
//------------------------------------------------------------------------------

bool Pdf::write_pdf(const string& filename)
{
    xref.set_id(filename);

    if(metadata.title.empty())
        metadata.title = filename;
    metadata.update();

    File file;
    if(!file.open(filename.c_str(), File::Access::Create)){
        error("Cannot open \"%s\" for writing", filename.c_str());
        return false;
    }

    uint32_t file_pointer = 0;
    file_pointer += file.write("%PDF-2.0\n");
    file_pointer += file.write("%\xE2\xE3\xCF\xD3\n");

    for(const auto& object: indirect_list){
        xref.add_normal(file_pointer);
        file_pointer += file.write(object->get_body());
    }

    uint32_t xref_offset = file_pointer;
    file_pointer += file.write(xref.gen_output(xref_offset));
    file_pointer += file.write("startxref\n");
    file_pointer += file.write(to_string(xref_offset));
    file_pointer += file.write("\n%%EOF\n");

    return true;
}
//------------------------------------------------------------------------------

