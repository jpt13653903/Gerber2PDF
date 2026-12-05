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

#ifndef PDF_FontMetrics_h
#define PDF_FontMetrics_h
//------------------------------------------------------------------------------

#include "afm/Parser.h"
#include <stdio.h>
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
            void fixDoubleRed(Metric* container, Kerning* N);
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
            void    restructure (Metric*     N);
            void    fixDoubleRed(Metric*     N);
            bool    insert      (Metric*     Node);
            Metric* findMetric  (const char* name);

            Metric*  metrics;    // Red-Black tree (sorted by name)
            Metric** characters; // Array; Index to the items in the tree

            afm::Parser  theParser;
            afm::Parser* parser;

            int  compare(const char* s1, const char* s2);

            bool getFontMetrics(); // The root of the parser

            bool getCharMetrics();

            bool getKernData ();
            bool getKernPairs();

        public:
            FontMetrics();
           ~FontMetrics();

            // Used by Type3Font to load the metrics, do not use directly
            bool loadAFM(afm::Parser* parser);

            // Loads the metrics from an AFM file
            bool loadAFM(const char* fileName);

            // Changes the encoding to Windows ANSI
            // Call after loading the metrics
            void setWinANSI();

            char* fontName;
            BOX   box;

            void addMetric(
                const char* name,
                double      left,
                double      bottom,
                double      right,
                double      top,
                double      advance
            );
            void addKerning (const char* name1, const char* name2, double offset);
            void setEncoding(int code, const char* name);

            bool     hasGlyph(char c);
            unsigned glyphCount();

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

            void getRect(
                const char* string,
                double*     left,
                double*     bottom,
                double*     right,
                double*     top
            );
            void getRect(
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

