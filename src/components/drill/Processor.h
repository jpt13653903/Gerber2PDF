/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef drill_Processor_h
#define drill_Processor_h
//------------------------------------------------------------------------------

#include <stdint.h>
#include <map>
//------------------------------------------------------------------------------

namespace drill {
    class Processor{
        private: // Types
            struct Format{
                bool omit_trailing_zeros = true;
                bool absolute            = true;
                int  int_digits          = 0;
                int  fraction_digits     = 0;
            };

            enum class Unit{
                Unknown,
                Millimetres,
                Inches
            };

            struct Coordinate{
                int x = 0;
                int y = 0;
            };

            enum class Mode{
                Drill,
                RouteLinear,
                RouteClockwise,
                RouteCounterClockwise,
                RouteCannedClockwise,
                RouteCannedCounterClockwise,
            };

            enum class Z_Axis{
                Routing,
                Retracted
            };
        //----------------------------------------------------------------------

        private: // State
            Format format;
            Unit   unit = Unit::Unknown;

            Coordinate current;
            Coordinate next_point;
            Coordinate next_offset;

            Mode   mode   = Mode::Drill;
            Z_Axis z_axis = Z_Axis::Retracted;

            std::map<int, double> tools;
            int tool = -1;
        //----------------------------------------------------------------------

        private: // Private methods
            double get_coordinate(int64_t value, int digits);
        //----------------------------------------------------------------------

        public: // Public interface
            Processor();
           ~Processor();

            void use_inches();
            void use_mm();

            void omit_leading_zeros();
            void omit_trailing_zeros();

            void use_absolute();
            void use_incremental();

            void set_format(int int_digits, int fraction_digits);
            bool format_valid();

            bool define_tool(int index, double diameter);
            bool select_tool(int index);
            bool select_next_tool();

            void use_drill();
            void use_route_linear();
            void use_clockwise_circular();
            void use_counter_clockwise_circular();
            void use_clockwise_canned();
            void use_counter_clockwise_canned();

            void set_routing();
            void set_retracted();

            void next_x(int64_t value, int digits);
            void next_y(int64_t value, int digits);
            void next_i(int64_t value, int digits);
            void next_j(int64_t value, int digits);
            void next_a(int64_t value, int digits);

            void drill_slot();
            void end_of_word();
            void repeat_hole(int repeats);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------


