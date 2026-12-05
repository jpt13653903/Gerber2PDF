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

#include "Render.h"
//------------------------------------------------------------------------------

namespace gerber {
    class Render;

    class Macro {
        private:
            enum PRIMITIVE{
                pComment       =  0,
                pCircle        =  1,
                pLineVector    =  2,
                pLineVector2   = 20,
                pLineCenter    = 21,
                pLineLowerLeft = 22,
                pEndOfFile     =  3,
                pOutline       =  4,
                pPolygon       =  5,
                pMoire         =  6,
                pThermal       =  7,
                pAssignment    = -1,
            };

            enum OPERATOR{
                opAdd,
                opSubtract,
                opMultiply,
                opDivide,

                opVariable,
                opLiteral
            };

            struct OperatorItem{
                OPERATOR      operation;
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
                PRIMITIVE      primitive;
                OperatorItem** modifier; // Modifier Tree for each modifier in the array
                int            modifierCount;
                int            index;    // Used for assignment primitives

                PrimitiveItem* next;

                PrimitiveItem();
               ~PrimitiveItem();
            };
            PrimitiveItem* primitives;
            PrimitiveItem* primitivesLast;
            void add(PrimitiveItem* primitive);

            Render* renderList;
            Render* renderLast;
            void add(Render* render);

            double evaluate(OperatorItem* root);

            void renderLine(
                double x1, double y1,
                double x2, double y2,
                double x3, double y3,
                double x4, double y4,
                double xR, double yR, // Rotation Center
                double A
            );

            bool renderCircle       (PrimitiveItem* primitive);
            bool renderLineVector   (PrimitiveItem* primitive);
            bool renderLineCenter   (PrimitiveItem* primitive);
            bool renderLineLowerLeft(PrimitiveItem* primitive);
            bool renderOutline      (PrimitiveItem* primitive);
            bool renderPolygon      (PrimitiveItem* primitive);
            bool renderMoire        (PrimitiveItem* primitive);
            bool renderThermal      (PrimitiveItem* primitive);
            bool renderAssignment   (PrimitiveItem* primitive);

            double* modifiers;
            int     modifierCount;
            bool    newModifiers;
            bool    exposure;

            const char* buffer;
            unsigned    length;
            unsigned    index;
            bool        inches;

            double get_mm(double number);

            bool getFloat  (double* number);
            bool integer   (int*    integer);
            void whiteSpace();

            OperatorItem* modifier  ();
            OperatorItem* term      ();
            OperatorItem* factor    ();
            OperatorItem* variable  ();

            bool primitive     ();
            bool comment       ();
            bool circle        ();
            bool line_Vector   ();
            bool line_Center   ();
            bool line_LowerLeft();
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
            Render* render(double* modifiers, int modifierCount);

            bool loadMacro(const char* buffer, unsigned length, bool inches);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

