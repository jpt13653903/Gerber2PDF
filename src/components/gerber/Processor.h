/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef gerber_Processor_h
#define gerber_Processor_h
//------------------------------------------------------------------------------

#include <string>
#include <vector>
//------------------------------------------------------------------------------

#include "source/Image.h"
//------------------------------------------------------------------------------

namespace gerber {
    class Processor{
        public: // Types
            struct Attribute{
                std::string              name;
                std::vector<std::string> fields;
            };
        //----------------------------------------------------------------------

        private: // Types
            struct Format{
                bool omit_trailing_zeros = false;
                bool absolute            = true;
                int  x_integer = 3;
                int  x_decimal = 6;
                int  y_integer = 3;
                int  y_decimal = 6;
            };

            enum class Unit{
                Millimetres,
                Inches
            };

            struct Coordinate{
                double x = 0;
                double y = 0;
            };

            enum class PlotMode{
                Linear,
                Linear10X,
                Linear0_1X,
                Linear0_01X,
                ClockwiseCircular,
                CounterClockwiseCircular,
            };

            enum class ArcMode{
                SingleQuadrant,
                MultiQuadrant
            };

            enum class Polarity{
                Dark,
                Clear
            };
        //----------------------------------------------------------------------

        private: // State
            bool enable_deprication_warnings = true;
            source::Image* image;

            Format format;
            Unit   unit = Unit::Millimetres;

            bool has_run_command = false;
            bool exposure = false;

            Coordinate current;
            Coordinate next_point;
            Coordinate next_offset;

            PlotMode plot_mode = PlotMode::Linear;
            ArcMode  arc_mode  = ArcMode::MultiQuadrant;
            Polarity polarity  = Polarity::Dark;

            bool   mirror   = false;
            double rotation = 0.0;
            double scaling  = 1.0;
        //----------------------------------------------------------------------

        private: // Private methods
            // Returns mm
            double get_coordinate(int64_t value, int digits, int integer, int decimal);
        //----------------------------------------------------------------------

        public: // Public interface
            Processor(bool enable_deprication_warnings, source::Image* image);
           ~Processor();

            void use_mm();
            void use_inches();

            void omit_leading_zeros();
            void omit_trailing_zeros();

            void use_absolute();
            void use_incremental();

            void set_format(int x_integer, int x_decimal, int y_integer, int y_decimal);
            void set_image_name(const std::string& name);
            void set_level_name(const std::string& name);

            void use_linear();
            void use_linear10X();
            void use_linear0_1X();
            void use_linear0_01X();

            void use_clockwise_circular();
            void use_counter_clockwise_circular();
            void use_single_quadrant();
            void use_multi_quadrant();

            void set_dark();
            void set_clear();

            void load_mirroring(bool X, bool Y);
            void load_rotation (double angle);
            void load_scaling  (double factor);

            void begin_region();
            void end_region();

            void begin_aperture_block(int index);
            void end_aperture_block();

            void begin_step_and_repeat(int    x_repeats,  int    y_repeats,
                                       double x_distance, double y_distance);
            void end_step_and_repeat();

            void file_attribute    (const Attribute& attribute);
            void aperture_attribute(const Attribute& attribute);
            void object_attribute  (const Attribute& attribute);
            void delete_attribute  (const std::string& name);

            void prepare_move();
            void prepare_tool();
            void prepare_flash();

            void plot();
            void move();
            void flash();
            void select_aperture(int code);

            void next_x(int64_t value, int digits);
            void next_y(int64_t value, int digits);
            void next_i(int64_t value, int digits);
            void next_j(int64_t value, int digits);

            void end_of_word();
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------


