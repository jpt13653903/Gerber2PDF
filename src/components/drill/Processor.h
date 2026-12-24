/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef drill_Processor_h
#define drill_Processor_h
//------------------------------------------------------------------------------

namespace drill {
    class Processor{
        private: // Types
            struct Format{
                bool omit_trailing_zeros = true;
                int  int_digits          = 0;
                int  fraction_digits     = 0;
            };

            enum class Unit{
                Millimetres,
                Inches
            };

            struct Coordinate{
                int x = 0;
                int y = 0;
            };

            enum class Mode{
                Drill,
                Route_Move,
                Route_Linear,
                Route_CW,
                Route_CCW,
                Route_Canned_CW,
                Route_Canned_CCW,
            } mode = Mode::Drill;

            enum class Z_Axis{
                Routing,
                Retracted
            } z_axis = Z_Axis::Retracted;
        //----------------------------------------------------------------------

        private: // State
            Format format;
            Unit   unit = Unit::Millimetres;

            Coordinate current;
            Coordinate next_point;
            Coordinate next_offset;

            int tool = -1;
        //----------------------------------------------------------------------

        public: // Public interface
            Processor();
           ~Processor();

            void use_inches();
            void use_mm();

            void omit_leading_zeros();
            void omit_trailing_zeros();

            void set_format(int int_digits, int fraction_digits);

            void define_tool(int index, double diameter);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------


