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

#include <stdio.h>
#include <vector>
//------------------------------------------------------------------------------

#include "zlib/zlib.h"
#include "toolbox/Platform.h"
#include "toolbox/fancy_print_macros.h"
#include "Deflate.h"
//------------------------------------------------------------------------------

using namespace std;
//------------------------------------------------------------------------------

Deflate::Deflate(){
}
//------------------------------------------------------------------------------

unsigned char* Deflate::deflate(unsigned char* buffer, unsigned* length)
{
    const int chunk = 64<<10;

    int ret;
    unsigned char out[chunk];

    z_stream stream;
    stream.zalloc = Z_NULL;
    stream.zfree  = Z_NULL;
    stream.opaque = Z_NULL;
    ret = deflateInit(&stream, Z_BEST_COMPRESSION);
    if(ret != Z_OK) return 0;

    stream.next_in = buffer;
    stream.avail_in = *length;

    vector<unsigned char> result;

    do{
        stream.avail_out = chunk;
        stream.next_out = out;
        ret = ::deflate(&stream, Z_FINISH);
        assert(ret != Z_STREAM_ERROR);
        unsigned have = chunk - stream.avail_out;

        for(unsigned n = 0; n < have; n++) result.push_back(out[n]);
    } while (stream.avail_out == 0);

    assert(stream.avail_in == 0);
    assert(ret == Z_STREAM_END);

    deflateEnd(&stream);

    int n  = 0;
    buffer = new unsigned char[result.size()];
    for(auto Element: result) buffer[n++] = Element;
    *length = n;

    return buffer;
}
//------------------------------------------------------------------------------

unsigned char* Deflate::inflate(unsigned char* buffer, unsigned* length)
{
    const int chunk = 64<<10;

    int ret;
    unsigned char out[chunk];

    z_stream stream;
    stream.zalloc   = Z_NULL;
    stream.zfree    = Z_NULL;
    stream.opaque   = Z_NULL;
    stream.avail_in = 0;
    stream.next_in  = Z_NULL;
    ret = inflateInit(&stream);
    if(ret != Z_OK) return 0;

    stream.next_in  = buffer;
    stream.avail_in = *length;

    vector<unsigned char> result;

    do{
        stream.avail_out = chunk;
        stream.next_out = out;
        ret = ::inflate(&stream, Z_FINISH);
        assert(ret != Z_STREAM_ERROR);
        unsigned have = chunk - stream.avail_out;

        for(unsigned n = 0; n < have; n++) result.push_back(out[n]);
    } while (stream.avail_out == 0);

    assert(stream.avail_in == 0);
    assert(ret == Z_STREAM_END);

    inflateEnd(&stream);

    int n  = 0;
    buffer = new unsigned char[result.size()];
    for(auto Element: result) buffer[n++] = Element;
    *length = n;

    return buffer;
}
//------------------------------------------------------------------------------
