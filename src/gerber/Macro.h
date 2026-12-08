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

// The EBNF used for parsing is:
//  Macro          = Primitive "*" {Primitive "*"};
//  Primitive      = Comment     | Circle         | Line_Vector |
//                   Line_Center | Line_LowerLeft | Outline     |
//                   Polygon     | Moire          | Thermal     |
//                   Assignment  ;
//  Comment        =  "0"         {"," Modifier};
//  Circle         =  "1"         {"," Modifier};
//  Line_Vector    = ("2" | "20") {"," Modifier};
//  Line_Center    =  "21"        {"," Modifier};
//  Line_LowerLeft =  "22"        {"," Modifier};
//  Outline        =  "4"         {"," Modifier};
//  Polygon        =  "5"         {"," Modifier};
//  Moire          =  "6"         {"," Modifier};
//  Thermal        =  "7"         {"," Modifier};
//  Assignment     = Variable "=" Modifier;
//  Modifier       = Term   {("+" | "-"      ) Term};
//  Term           = Factor {("x" | "X" | "/") Factor};
//  Factor         = ["+" | "-"] (("(" Modifier ")") | Variable | Float);
//  Variable       = "$" Integer;
//------------------------------------------------------------------------------

#ifndef Gerber_Macro_h
#define Gerber_Macro_h
//------------------------------------------------------------------------------

#include "gerber/Render.h"
//------------------------------------------------------------------------------

namespace gerber {
    class Render;

    class Macro {
        private:
            enum class Primitive{
                Comment       =  0,
                Circle        =  1,
                LineVector    =  2,
                LineVector2   = 20,
                LineCenter    = 21,
                LineLowerLeft = 22,
                EndOfFile     =  3,
                Outline       =  4,
                Polygon       =  5,
                Moire         =  6,
                Thermal       =  7,
                Assignment    = -1,
            };

            enum class Operator{
                Add,
                Subtract,
                Multiply,
                Divide,

                Variable,
                Literal
            };

            struct OperatorItem{
                Operator      operation;
                OperatorItem* left;
                OperatorItem* right;

                union{
                    int    index; // Variable Index
                    double value; // Literal Value
                };

                OperatorItem();
               ~OperatorItem();
            };

            struct PrimitiveItem{
                Primitive      primitive;
                OperatorItem** modifier; // Modifier Tree for each modifier in the array
                int            modifier_count;
                int            index;    // Used for assignment primitives

                PrimitiveItem* next;

                PrimitiveItem();
               ~PrimitiveItem();
            };
            PrimitiveItem* primitives;
            PrimitiveItem* primitives_last;
            void add(PrimitiveItem* primitive);

            Render* render_list;
            Render* render_last;
            void add(Render* render);

            double evaluate(OperatorItem* root);

            void render_line(
                double x1, double y1,
                double x2, double y2,
                double x3, double y3,
                double x4, double y4,
                double x_r, double y_r, // Rotation Center
                double A
            );

            bool render_circle        (PrimitiveItem* primitive);
            bool render_line_vector   (PrimitiveItem* primitive);
            bool render_line_center   (PrimitiveItem* primitive);
            bool render_line_lower_left(PrimitiveItem* primitive);
            bool render_outline      (PrimitiveItem* primitive);
            bool render_polygon      (PrimitiveItem* primitive);
            bool render_moire        (PrimitiveItem* primitive);
            bool render_thermal      (PrimitiveItem* primitive);
            bool render_assignment   (PrimitiveItem* primitive);

            double* modifiers;
            int     modifier_count;
            bool    new_modifiers;
            bool    exposure;

            const char* buffer;
            unsigned    length;
            unsigned    index;
            bool        inches;

            double get_mm(double number);

            bool get_float  (double* number);
            bool integer    (int*    integer);
            void white_space();

            OperatorItem* modifier  ();
            OperatorItem* term      ();
            OperatorItem* factor    ();
            OperatorItem* variable  ();

            bool primitive     ();
            bool comment       ();
            bool circle        ();
            bool line_vector   ();
            bool line_center   ();
            bool line_lower_left();
            bool outline       ();
            bool polygon       ();
            bool moire         ();
            bool thermal       ();
            bool assignment    ();

        public:
            Macro();
           ~Macro();

            char* name;

            // Modifiers is a null-terminated array
            // Returns a new list of render commands => The user must free the memory
            Render* render(double* modifiers, int modifier_count);

            bool load_macro(const char* buffer, unsigned length, bool inches);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

