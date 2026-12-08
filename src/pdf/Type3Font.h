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

// The s3f file format:
//  File     = Header "StartFontGlyphs" count {GlyphDef} "EndFontGlyphs";
//  Header   = The "afm" file format until the EndFontMetrics tag;
//  GlyphDef = "StartGlyph" name Graphics "EndGlyph";
//  Graphics = Operator {Argument};
//  Operator:
//
//   CS      Cap Style  1 = Round
//   JS      Join Style 1 = Round
//   LW      Line width 1 argument
//
//   Rect    Rectangle  x y w h
//   Circ    Circle     x y r
//   Ellipse Ellipse    x y rx ry
//   BL      Begin Line x y
//
//   L       Line         x y
//   A       Arc          x y a
//   B       Cubic Bezier c1x c1y c2x c2y x y
//   C       Close
//
//   S       Stroke
//   F       Fill
//   FS      Fill and Stroke

//------------------------------------------------------------------------------

#ifndef PDF_Type3Font_h
#define PDF_Type3Font_h
//------------------------------------------------------------------------------

#include "pdf/Font.h"
#include "pdf/Array.h"
#include "pdf/Contents.h"
#include "pdf/Resources.h"
#include "pdf/FontDescriptor.h"

#include "afm/Parser.h"
//------------------------------------------------------------------------------

/// \todo Remember to implement the Composites section!

namespace pdf {
    class Type3Font : public Font{
        private:
            bool use_cmyk;

            Array  font_bbox;
            Number left;
            Number bottom;
            Number right;
            Number top;

            Array  font_matrix;
            Number zero;
            Number thousandth;

            Dictionary char_procs_dictionary;

            Dictionary encoding_dictionary;
            Name       encoding_type;
            Array      differences;
            Number*    differences_code;
            Name*      differences_name;

            Number  first_char;
            Number  last_char;

            Array    widths_array;
            Number*  the_widths;

            afm::Parser parser;

            int  compare(const char* s1, const char* s2);

            Contents*  get_glyph ();
            Contents** get_glyphs(unsigned* glyph_count);

            Contents** get_font_glyphs(unsigned* glyph_count); // The root of the parser

        public:
            Type3Font(const char* name, bool use_cmyk = false);
           ~Type3Font();

            // These are handled by PDF::AddType3Font and should not be used directly
            Indirect widths;
            Indirect encoding;
            Indirect char_procs;
            void     set_widths();
            void     set_encoding(); // Assumes SetWidths has been called

            // Call Update after changing Resources for the first time
            Resources resources;
            void update();

            // Returns a pointer to the contents structure of the new glyph.  The user is
            // responsible for adding it to the pdf indirect list, drawing the glyph and
            // deleting it after use.
            Contents* new_glyph(
                const char* name,
                double      left,
                double      bottom,
                double      right,
                double      top,
                double      advance
            );

            // Loads a T3F file (Type3 Font).  It has the same specification as an Adobe
            // AFM file, exept that it has a StartFontGlyphs...EndFontGlyphs section
            // appended to the end of the file.  It is the user's responsibility to add
            // the glyphs to the pdf Indirect list and delete the memory afterwards. All
            // glyph streams are deflated.
            Contents** load_t3f(const char* file_name, unsigned* glyph_count);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

