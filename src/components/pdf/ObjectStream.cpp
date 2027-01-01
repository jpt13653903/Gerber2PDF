/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "pdf/ObjectStream.h"
using namespace pdf;
//------------------------------------------------------------------------------

using std::string;
using std::to_string;

using pdf::objects::Indirect;
//------------------------------------------------------------------------------

ObjectStream::ObjectStream():
    type("ObjStm")
{
    parameters["Type"]  = &type;
    parameters["N"]     = &count;
    parameters["First"] = &first;
}
//------------------------------------------------------------------------------

int ObjectStream::add(const objects::Indirect& object)
{
    uint32_t offset = buffer.size();
    buffer += object.object->stringify();

    if(!table.empty()) table += ' ';
    table += to_string(object.reference) + ' ';
    table += to_string(offset);

    return count.value++;
}
//------------------------------------------------------------------------------

string ObjectStream::gen_output(int reference)
{
    stream = table;
    stream += '\n';
    first.value = stream.size();
    stream += buffer;

    deflate();

    Indirect indirect(reference, this);
    return indirect.get_body();
}
//------------------------------------------------------------------------------

