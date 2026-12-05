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

#include "Stream.h"
#include "Array.h"
#include "Number.h"
#include "pdf/String.h"
#include "Opaque.h"
//------------------------------------------------------------------------------

namespace pdf {
    class Font;
    class Form;
    class Image;

    class Contents : public Stream{
        public:
            enum CapStyle{
                csButt   = 0,
                csRound  = 1,
                csSquare = 2
            };

            enum JoinStyle{
                jsMiter = 0,
                jsRound = 1,
                jsBevel = 2
            };

        private:
            bool     useCMYK;
            Font*    currentFont;
            double   fontSize; // The current font size
            double   X, Y;     // The current point when drawing lines

            void cm(double a, double b, double c, double d, double e, double f,
                            bool append = true);

            void rgb_to_CMYK(double  red , double  green  , double  blue,
                             double& cyan, double& magenta, double& yellow, double& black);
            void cmyk_to_RGB(double  cyan, double  magenta, double  yellow, double  black,
                             double& red , double& green  , double& blue);

        public:
            Contents(bool useCMYK = false);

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

            void lineWidth(double    width);
            void lineCap  (CapStyle  style);
            void lineJoin (JoinStyle style);
            void lineStyle(double  on, double  off, double phase);
            void lineStyle(double* on, double* off, int count, double phase);

            void strokeColour(double red , double green  , double blue);                 // [0.0, 1.0]
            void strokeColour(double cyan, double magenta, double yellow, double black); // [0.0, 1.0]
            void fillColour  (double red , double green  , double blue);                 // [0.0, 1.0]
            void fillColour  (double cyan, double magenta, double yellow, double black); // [0.0, 1.0]
            void opaque      (Opaque* opaque);

            // Use these to begin a line
            void rectangle(double x, double y, double w, double h);
            void circle   (double x, double y, double r); // < 4 ppm error (8x bezier)
            void ellipse  (double x, double y, double rx, double ry);
            void beginLine(double x, double y);

            // Use these to add line segments
            void line  (double   x, double   y);
            void arc   (double   x, double   y,  // Center; < 4 ppm error
                                    double   a);             // Angle [deg], positive => CCW
            void arcTo (double   x, double   y,  // Center; < 4 ppm error
                                    double   a,              // Angle [deg], positive => CCW
                                    double  ex, double  ey); // End-point (forced)
            void bezier(double c1x, double c1y,  // Control point 1
                                    double c2x, double c2y,  // Control point 2
                                    double   x, double   y); // Final   point
            void close ();

            // Use these to draw the line
            void stroke     ();
            void fill       ();
            void fillEvenOdd();
            void fillStroke ();
            void clip       (); // Add to clipping path

            // Use these to draw text
            void beginText  ();
            void textPos    (double x, double y);
            void textPos_mm (double x, double y);
            void lineSpacing(double spacing);
            void font       (Font* font, double size);
            void raise      (double raise);
            void text       (const char* text); // null-terminated
            void text       (const char* text, int length);
            void subscript  (const char* text);
            void superscript(const char* text);
            void newLine    ();
            void endText    ();

            // Use these to draw XObjects
            void form (Form*  form);
            void image(Image* image, double scale = 1.0);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

