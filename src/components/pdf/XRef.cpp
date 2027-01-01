/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "pdf/XRef.h"
using namespace pdf;
//------------------------------------------------------------------------------

#include <time.h>

using std::string;
//------------------------------------------------------------------------------

#include "toolbox/Md5.h"

using toolbox::Md5;
//------------------------------------------------------------------------------

using pdf::objects::Indirect;
//------------------------------------------------------------------------------

XRef::XRef():
    type("XRef"),
    field1_width(1), field2_width(4), field3_width(2)
{
    parameters["Type"] = &type;
    parameters["Size"] = &size;
    parameters["W"]    = &field_widths;
    parameters["ID"]   = &id_array;

    id_array.items.push_back(&identifier);
    id_array.items.push_back(&identifier);

    field_widths.items.push_back(&field1_width);
    field_widths.items.push_back(&field2_width);
    field_widths.items.push_back(&field3_width);

    add_entry(0, 0, 0xFFFF);
}
//------------------------------------------------------------------------------

void XRef::add_entry(int type, uint32_t field2, uint16_t field3)
{
    stream += type & 0xFF;

    stream += (field2 >> 24) & 0xFF;
    stream += (field2 >> 16) & 0xFF;
    stream += (field2 >>  8) & 0xFF;
    stream += (field2      ) & 0xFF;

    stream += (field3 >>  8) & 0xFF;
    stream += (field3      ) & 0xFF;

    size.value++;
}
//------------------------------------------------------------------------------

void XRef::add_normal(uint32_t offset)
{
    add_entry(1, offset, 0);
}
//------------------------------------------------------------------------------

void XRef::add_packed(int object_stream, int index)
{
    add_entry(2, object_stream, index);
}
//------------------------------------------------------------------------------

static string current_datetime()
{
    const time_t now = time(nullptr);
    char buf[32];
    const size_t len = strftime(buf, 32, "%Y-%m-%d %H:%M:%S", localtime(&now));
    return string(buf, len);
}
//------------------------------------------------------------------------------

void XRef::set_root(const Indirect& root)
{
    parameters["Root"] = &root;
}
//------------------------------------------------------------------------------

void XRef::set_id(const string& filename)
{
    string source = current_datetime();
    source += filename;

    Md5      md5;
    uint32_t digest[4];
    md5.digest((uint8_t*)source.c_str(), source.length(), digest);

    identifier.value.clear();
    for(int n = 0; n < 4; n++){
        for(int shift = 0; shift < 32; shift += 8){
            identifier.value += (char)((digest[n] >> shift) & 0xFF);
        }
    }
}
//------------------------------------------------------------------------------

string XRef::gen_output(uint32_t offset)
{
    if(!reference){
        reference = size.value;
        add_normal(offset);
    }

    #ifndef DEBUG
        deflate();
    #endif

    Indirect indirect(reference, this);
    return indirect.get_body();
}
//------------------------------------------------------------------------------

