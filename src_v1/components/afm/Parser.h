/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef afm_Parser_h
#define afm_Parser_h
//------------------------------------------------------------------------------

#include "toolbox/File.h"
//------------------------------------------------------------------------------

namespace afm {
    class Parser{
        private:
            toolbox::File file;
            char*       buffer;
            unsigned    index;
            unsigned    length;

            bool find_end(char* key);

            int  compare(const char* s1, const char* s2);

        public:
            Parser();
           ~Parser();

            bool open (const char* file_name);
            void close();

            bool  get_end_of_line ();
            void  get_white_space(); // space; newline; tab
            char* get_line      (); // Returns a string, caller must free it, excludes EOL

            bool get_key       (char*      key);
            bool get_string    (char*      string); // Terminated by end-of-line
            bool get_name      (char*      name);   // Terminated by whitespace
            bool get_number    (double*    number);
            bool get_hex_integer(unsigned* integer);
            bool get_integer   (int*       integer);
            bool get_boolean   (bool*      boolean);

            // If Key starts with `Start', ignore the section, else ignore the line
            bool ignore(char* key);

            // Ignores until newline or byte after a semicolon
            bool ignore_char_section();
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------
