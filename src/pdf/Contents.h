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

#ifndef PDF_Contents_h
#define PDF_Contents_h
//------------------------------------------------------------------------------

#include <math.h>
//------------------------------------------------------------------------------

#include "pdf/Stream.h"
#include "pdf/Array.h"
#include "pdf/Number.h"
#include "pdf/String.h"
#include "pdf/Opaque.h"
//------------------------------------------------------------------------------

namespace pdf {
    class Font;
    class Form;
    class Image;

    class Contents : public Stream{
        public:
            enum class CapStyle{
                Butt   = 0,
                Round  = 1,
                Square = 2
            };

            enum class JoinStyle{
                Miter = 0,
                Round = 1,
                Bevel = 2
            };

        private:
            bool     use_cmyk;
            Font*    current_font;
            double   font_size; // The current font size
            double   X, Y;      // The current point when drawing lines

            void cm(double a, double b, double c, double d, double e, double f,
                            bool append = true);

            void rgb_to_cmyk(double  red , double  green  , double  blue,
                             double& cyan, double& magenta, double& yellow, double& black);
            void cmyk_to_rgb(double  cyan, double  magenta, double  yellow, double  black,
                             double& red , double& green  , double& blue);

        public:
            Contents(bool use_cmyk = false);

            void push();
            void pop();

            void use_mm(); // Transforms the space such that all dimentions are in mm

            void pretranslate(double x, double y);
            void prescale    (double x, double y);
            void prerotate   (double angle);
            void preskew     (double alpha, double beta);

            void translate   (double x, double y);
            void scale       (double x, double y);
            void rotate      (double angle);
            void skew        (double alpha, double beta);

            void line_width(double    width);
            void line_cap  (CapStyle  style);
            void line_join (JoinStyle style);
            void line_style(double  on, double  off, double phase);
            void line_style(double* on, double* off, int count, double phase);

            void stroke_colour(double red , double green  , double blue);                 // [0.0, 1.0]
            void stroke_colour(double cyan, double magenta, double yellow, double black); // [0.0, 1.0]
            void fill_colour  (double red , double green  , double blue);                 // [0.0, 1.0]
            void fill_colour  (double cyan, double magenta, double yellow, double black); // [0.0, 1.0]
            void opaque       (Opaque* opaque);

            // Use these to begin a line
            void rectangle(double x, double y, double w, double h);
            void circle   (double x, double y, double r); // < 4 ppm error (8x bezier)
            void ellipse  (double x, double y, double rx, double ry);
            void begin_line(double x, double y);

            // Use these to add line segments
            void line  (double   x, double    y);
            void arc   (double   x, double    y,  // Center; < 4 ppm error
                                    double    a);             // Angle [deg], positive => CCW
            void arc_to (double   x, double   y,  // Center; < 4 ppm error
                                    double    a,             // Angle [deg], positive => CCW
                                    double  ex, double  ey); // End-point (forced)
            void bezier(double c1x, double c1y,  // Control point 1
                                    double c2x, double c2y,  // Control point 2
                                    double   x, double   y); // Final   point
            void close ();

            // Use these to draw the line
            void stroke     ();
            void fill       ();
            void fill_even_odd();
            void fill_stroke ();
            void clip        (); // Add to clipping path

            // Use these to draw text
            void begin_text  ();
            void text_pos    (double x, double y);
            void text_pos_mm (double x, double y);
            void line_spacing(double spacing);
            void font       (Font* font, double size);
            void raise      (double raise);
            void text       (const char* text); // null-terminated
            void text       (const char* text, int length);
            void subscript  (const char* text);
            void superscript(const char* text);
            void new_line    ();
            void end_text    ();

            // Use these to draw XObjects
            void form (Form*  form);
            void image(Image* image, double scale = 1.0);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

