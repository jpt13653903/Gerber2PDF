/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "pdf/objects/Stream.h"
using namespace pdf::objects;
//------------------------------------------------------------------------------

#include "toolbox/FancyPrint.h"
#include "zlib/zlib.h"

using std::string;
//------------------------------------------------------------------------------

Stream::Stream()
{
    may_deflate = true;
}
//------------------------------------------------------------------------------

void Stream::deflate()
{
    if(!filter.value.empty()) return;

    uLongf size = compressBound(this->stream.size());
    string result(size, '\0');
    int ret = compress2((Bytef*)result.data(), &size,
                        (const Bytef*)this->stream.data(), this->stream.size(),
                        Z_BEST_COMPRESSION);
    if(ret != Z_OK){
        warning("Failure while compressing stream");
        return;
    }
    result.resize(size);

    // 21 is the length added by "/Filter /FlateDecode"
    if(result.size()+21 < this->stream.size()){
        this->stream = std::move(result);
        filter.value = "FlateDecode";
        parameters["Filter"] = &filter;
    }
}
//------------------------------------------------------------------------------

string Stream::stringify() const
{
    length.value = stream.size();

    // Place at the end of the dictionary, so that Type and Subtype is first
    parameters["Length"] = &length;

    string result = parameters.stringify();
    result += "\nstream\n";
    result += stream;
    result += "\nendstream";

    return result;
}
//------------------------------------------------------------------------------

