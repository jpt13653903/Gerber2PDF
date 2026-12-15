/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "Deflate.h"
//------------------------------------------------------------------------------

#include <vector>
#include "zlib/zlib.h"
#include "toolbox/FancyPrint.h"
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
        check(ret != Z_STREAM_ERROR);
        unsigned have = chunk - stream.avail_out;

        for(unsigned n = 0; n < have; n++) result.push_back(out[n]);
    } while (stream.avail_out == 0);

    check(stream.avail_in == 0);
    check(ret == Z_STREAM_END);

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
        check(ret != Z_STREAM_ERROR);
        unsigned have = chunk - stream.avail_out;

        for(unsigned n = 0; n < have; n++) result.push_back(out[n]);
    } while (stream.avail_out == 0);

    check(stream.avail_in == 0);
    check(ret == Z_STREAM_END);

    inflateEnd(&stream);

    int n  = 0;
    buffer = new unsigned char[result.size()];
    for(auto Element: result) buffer[n++] = Element;
    *length = n;

    return buffer;
}
//------------------------------------------------------------------------------
