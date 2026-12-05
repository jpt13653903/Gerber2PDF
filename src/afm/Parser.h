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

#ifndef AFM_Parser_h
#define AFM_Parser_h
//------------------------------------------------------------------------------

#include "FileWrapper.h"
//------------------------------------------------------------------------------

namespace afm {
    class Parser{
        private:
            FileWrapper file;
            char*       buffer;
            unsigned    index;
            unsigned    length;

            bool findEnd(char* key);

            int  compare(const char* s1, const char* s2);

        public:
            Parser();
           ~Parser();

            bool open (const char* fileName);
            void close();

            bool  getEndOfLine ();
            void  getWhiteSpace(); // space; newline; tab
            char* getLine      (); // Returns a string, caller must free it, excludes EOL

            bool getKey       (char*     key);
            bool getString    (char*     string); // Terminated by end-of-line
            bool getName      (char*     name);   // Terminated by whitespace
            bool getNumber    (double*   number);
            bool getHexInteger(unsigned* integer);
            bool getInteger   (int*      integer);
            bool getBoolean   (bool*     boolean);

            // If Key starts with `Start', ignore the section, else ignore the line
            bool ignore(char* key);

            // Ignores until newline or byte after a semicolon
            bool ignoreCharSection();
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------
