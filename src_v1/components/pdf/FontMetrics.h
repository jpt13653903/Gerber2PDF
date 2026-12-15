/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_FontMetrics_h
#define pdf_FontMetrics_h
//------------------------------------------------------------------------------

#include "afm/Parser.h"
//------------------------------------------------------------------------------

namespace pdf {
    class FontMetrics{
        public:
            struct BOX{
                double left;
                double right;
                double top;
                double bottom;

                BOX();
            };

        private:
            struct Kerning{
                char*  name;
                double offset;

                bool     red;
                Kerning* left;
                Kerning* right;
                Kerning* parent;

                Kerning();
               ~Kerning();
            };
            struct Metric;
            void restructure (Metric* container, Kerning* N);
            void fix_double_red(Metric* container, Kerning* N);
            bool insert      (Metric* container, Kerning* Node);

            struct Metric{
                int      code;
                char*    name;
                double   advance; // The x-increment till the next character
                BOX      box;
                Kerning* kerning; // Red-Black tree (sorted by name)

                bool    red;
                Metric* left;
                Metric* right;
                Metric* parent;

                Metric();
               ~Metric();
            };
            void    restructure (Metric*      N);
            void    fix_double_red(Metric*    N);
            bool    insert       (Metric*     Node);
            Metric* find_metric  (const char* name);

            Metric*  metrics;    // Red-Black tree (sorted by name)
            Metric** characters; // Array; Index to the items in the tree

            afm::Parser  the_parser;
            afm::Parser* parser;

            int  compare(const char* s1, const char* s2);

            bool get_font_metrics(); // The root of the parser

            bool get_char_metrics();

            bool get_kern_data ();
            bool get_kern_pairs();

        public:
            FontMetrics();
           ~FontMetrics();

            // Used by Type3Font to load the metrics, do not use directly
            bool load_afm(afm::Parser* parser);

            // Loads the metrics from an AFM file
            bool load_afm(const char* file_name);

            // Changes the encoding to Windows ANSI
            // Call after loading the metrics
            void set_win_ansi();

            char* font_name;
            BOX   box;

            void add_metric(
                const char*  name,
                double       left,
                double       bottom,
                double       right,
                double       top,
                double       advance
            );
            void add_kerning (const char* name1, const char* name2, double offset);
            void set_encoding(int code, const char* name);

            bool     has_glyph(char c);
            unsigned glyph_count();

            // Returns the code of the named character
            //  -1 => Glyph has no code
            //  -2 => Name not found
            int    code(const   char* name);
            void   name(char c, char* name);

            double left   (char c);
            double bottom (char c);
            double right  (char c);
            double top    (char c);
            double width  (char c);
            double height (char c);
            double advance(char c);
            double kerning(char c1, char c2);

            void get_rect(
                const char* string,
                double*     left,
                double*     bottom,
                double*     right,
                double*     top
            );
            void get_rect(
                const char* string,
                unsigned    length,
                double*     left,
                double*     bottom,
                double*     right,
                double*     top
            );
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

