/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#define DEBUG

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
#include "pdf/objects/Stream.h"

using pdf::objects::Object;
using pdf::objects::Indirect;
using pdf::objects::Stream;

using pdf::Page;
using pdf::OptionalGroup;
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

    auto& outlines_indirect = new_indirect(outlines);
    catalogue.set_outlines(outlines_indirect);
    outlines.set_indirect (outlines_indirect);

    catalogue.set_optional_content(optional_content);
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

    auto& the_page = pages.new_page();
    auto& page     = new_indirect(the_page);
    pages.add_page(page);
    if(pages.get_count() == 1)
        catalogue.set_open_fit(page);

    auto& the_outline = outlines.new_child();
    outlines.add_child(new_indirect(the_outline));

    // TODO: These should be based on the Gerber attributes
    // for(int n = 0; n < 10; n++){
    //     auto& the_suboutline = the_outline.new_child();
    //     the_outline.add_child(new_indirect(the_suboutline));

    //     the_suboutline.set_title(name + ": " + to_string(n));
    //     the_suboutline.set_destination(page);
    // }

    the_outline.set_title(name);
    the_outline.set_destination(page);

    return the_page;
}
//------------------------------------------------------------------------------

const Indirect& Pdf::new_optional(const string& name)
{
    optional_groups.push_back(make_unique<OptionalGroup>(name));
    auto& the_group = *optional_groups.back();

    auto& group = new_indirect(the_group);
    optional_content.add_entry(group);

    return group;
}
//------------------------------------------------------------------------------

static string get_stem(const string& filename)
{
    auto start = filename.find_last_of("/\\");
    start = (start == string::npos) ? 0 : start + 1;

    auto end = filename.find_last_of('.');
    if(end == string::npos || end <= start) end = filename.size();

    return filename.substr(start, end - start);
}
//------------------------------------------------------------------------------

bool Pdf::write_pdf(const string& filename)
{
    xref.set_id(filename);

    if(metadata.title.empty()){
        metadata.title = get_stem(filename);
    }
    metadata.update();

    File file;
    if(!file.open(filename.c_str(), File::Access::Create)){
        error("Cannot open \"%s\" for writing", filename.c_str());
        return false;
    }

    uint32_t file_pointer = 0;
    file_pointer += file.write("%PDF-2.0\n");
    file_pointer += file.write("%\xE2\xE3\xCF\xD3\n");

    int obj_stm_ref = indirect_list.size()+1;

    #ifdef DEBUG
        warning("Writing PDF in debug mode");
        constexpr bool busy_debugging = true;
    #else
        constexpr bool busy_debugging = false;
    #endif

    for(const auto& object: indirect_list){
        if(!busy_debugging && object->object->may_deflate){
            Stream* stream = (Stream*)dynamic_cast<const Stream*>(object->object);
            if(stream) stream->deflate();
        }
        if(!busy_debugging && object->object->may_pack){
            xref.add_packed(obj_stm_ref, object_stream.add(*object));
        }
        else{
            xref.add_normal(file_pointer);
            file_pointer += file.write(object->get_body());
        }
    }

    if(!busy_debugging){
        xref.add_normal(file_pointer);
        file_pointer += file.write(object_stream.gen_output(obj_stm_ref));
    }

    uint32_t xref_offset = file_pointer;
    file_pointer += file.write(xref.gen_output(xref_offset));
    file_pointer += file.write("startxref\n");
    file_pointer += file.write(to_string(xref_offset));
    file_pointer += file.write("\n%%EOF\n");

    return true;
}
//------------------------------------------------------------------------------

