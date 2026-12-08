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

#include "gerber/Macro.h"
#include "gerber/Render.h"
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

            Render* render_list;
            Render* last_render;

            void add(Render* render);

            void render_hole();
            void render_obround();
            void render_circle();
            void render_polygon();
            void render_rectangle();

            void render_aperture();

            // Standard Aperture (not Custom) modifiers
            double dimension_x; // Also used for outside diameter of circles
            double dimension_y;
            double hole_x; // For no hole, make this negative
            double hole_y; // For a round hole make this negative

            // Regular Polygon additional modifiers
            int    side_count; // Number of sides
            double rotation;   // Degrees of rotaion (rotate the whole thing CCW)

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
            void hole_circle   (double d);
            void hole_rectangle(double w, double h);

            // ApertureMacro: Modifiers is a null-terminated array
            // The user must free Macro
            // Modifiers is copied, so the original can be reused for something else
            void use_macro(Macro* macro, double* modifiers, int modifier_count);

            // Used to determine if it is a basic shape or not
            bool solid_obround();
            bool solid_circle();
            bool solid_rectangle();

            // Linked list of render commands
            // Memory freed automatically
            Render* render();
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

