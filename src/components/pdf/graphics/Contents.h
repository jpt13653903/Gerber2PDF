/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_graphics_Contents_h
#define pdf_graphics_Contents_h
//------------------------------------------------------------------------------

#include "pdf/objects/Stream.h"
//------------------------------------------------------------------------------

namespace pdf::graphics{
    class Contents: public pdf::objects::Stream{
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
            bool use_cmyk = false;

            struct Coordinate{
                double x = 0;
                double y = 0;
            } current;

            void add_number(int    i);
            void add_number(double d);

            void add_name(const std::string_view name);

            void current_matrix(double a, double b, double c, double d, double e, double f);

        public:
            Contents();
            void make_mm();
            void make_cmyk();

            void add(const std::string& contents);

            void push();
            void pop();

            void scale    (double factor);
            void translate(double x, double y);
            void rotate   (double angle);

            void line_width(double width);
            void line_cap  (CapStyle style);
            void line_join (JoinStyle style);
            void line_style(double on, double off, double phase);
            void line_style(double* on, double* off, int count, double phase);

            void stroke_colour(double grey);
            void fill_colour  (double grey);

            void stroke_colour(double red, double green, double blue);
            void fill_colour  (double red, double green, double blue);

            void stroke_colour(double cyan, double magenta, double yellow, double black);
            void fill_colour  (double cyan, double magenta, double yellow, double black);

            void use_pattern(const std::string& name);

            void move      (double   x, double   y);
            void line      (double   x, double   y);
            void rectangle (double   x, double   y, double w, double h);
            void bezier    (double c1x, double c1y,
                            double c2x, double c2y,
                            double   x, double   y);
            void arc_to    (double   x, double   y, double a, double ex, double ey);
            void arc       (double   x, double   y, double a);
            void circle    (double   x, double   y, double r);
            void ellipse   (double   x, double   y, double rx, double ry);

            void close();
            void stroke();
            void fill();
            void fill_even_odd();
            void fill_stroke();
            void clip();

            void graphics_state(const std::string& name);
            void form          (const std::string& name);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

