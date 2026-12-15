/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef Deflate_h
#define Deflate_h
//------------------------------------------------------------------------------

class Deflate{
    private:

    public:
        Deflate();

        // Returns newly allocated memory with the resulting data.
        // Length holds the length of the input and return buffers
        unsigned char* inflate(unsigned char* buffer, unsigned* length);
        unsigned char* deflate(unsigned char* buffer, unsigned* length);
};
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

