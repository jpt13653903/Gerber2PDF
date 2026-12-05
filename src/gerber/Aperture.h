//==============================================================================
// Copyright (C) John-Philip Taylor
// jpt13653903@gmail.com
//
// This file is part of a library that conforms to the ZLib and Deflate
// standards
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

#ifndef Gerber_Aperture_h
#define Gerber_Aperture_h
//------------------------------------------------------------------------------

#include <math.h>
//------------------------------------------------------------------------------

#include "Macro.h"
#include "Render.h"
//------------------------------------------------------------------------------

namespace gerber {
    class Macro;
    class Render;

    class Aperture{
        private:
            enum class Type{
                Circle,
                Rectangle,
                Obround,
                Polygon,
                Macro
            };

            Type type;

            Render* renderList;
            Render* lastRender;

            void add(Render* render);

            void renderHole();
            void renderObround();
            void renderCircle();
            void renderPolygon();
            void renderRectangle();

            void renderAperture();

            // Standard Aperture (not Custom) modifiers
            double dimensionX; // Also used for outside diameter of circles
            double dimensionY;
            double holeX; // For no hole, make this negative
            double holeY; // For a round hole make this negative

            // Regular Polygon additional modifiers
            int    sideCount; // Number of sides
            double rotation;  // Degrees of rotaion (rotate the whole thing CCW)

        public:
            Aperture();
           ~Aperture();

            // Image bounding box
            double left;
            double bottom;
            double right;
            double top;

            int  code; // The code to use in the D-Code to load this tool

            // Standard Aperture Generators
            void circle   (double d);
            void rectangle(double w, double h);
            void obround  (double w, double h);
            void polygon  (double w, int    n, double a); // Width; Side count; Rotation

            // Holes
            void holeCircle   (double d);
            void holeRectangle(double w, double h);

            // ApertureMacro: Modifiers is a null-terminated array
            // The user must free Macro
            // Modifiers is copied, so the original can be reused for something else
            void useMacro(Macro* macro, double* modifiers, int modifierCount);

            // Used to determine if it is a basic shape or not
            bool solidObround();
            bool solidCircle();
            bool solidRectangle();

            // Linked list of render commands
            // Memory freed automatically
            Render* render();
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

