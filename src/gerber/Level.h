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

#ifndef Gerber_Level_h
#define Gerber_Level_h
//------------------------------------------------------------------------------

#include <math.h>
//------------------------------------------------------------------------------

#include <stdio.h>
#include "toolbox/Platform.h"
#include "toolbox/fancy_print_macros.h"
#include "gerber/Globals.h"
#include "gerber/Enums.h"
#include "gerber/Render.h"
//------------------------------------------------------------------------------

namespace gerber {
    class Level{
        private: // Standard private members and functions
            Render* render_list; // Linked list of render commands
            Render* last_render; // Last render command used for easy additions

            void    add   (Render*  render );
            Render* add_new(Command command);

            bool   path; // Busy with path definition
            bool   outline_fill;
            double p_x, p_y; // Previous point used for relative data
            double f_x, f_y; // First point of polygon

            double get_mm(double number);

            double get_angle(
                double x1, double y1, // Start, relative to center
                double x2, double y2  // End, relative to center
            );

            void move (unsigned line_number);
            void line ();
            void arc  ();
            void flash();

            Aperture* current_aperture;
        //----------------------------------------------------------------------

        private: // Specifically used by ConvertStrokesToFills()
            class Segment{
                private:
                    bool closed = false; // true => closed; false => maybe closed

                public:
                    Render*  command_list = 0;
                    Render*  last_command = 0;
                    Segment* prev         = 0;
                    Segment* next         = 0;

                    void add     (Render* command);
                    bool is_closed();
                    void reverse ();
                    void isolate ();
            };
            Segment* segment_list = 0;
            Segment* last_segment = 0;

            Segment* find_neighbour(Segment* current);

            void new_segment     ();
            void extract_segments();
            void join_segments   ();
            void add_segments    ();
        //----------------------------------------------------------------------

        public: // Public interface
            Level(Level* previous_level, Unit units);
           ~Level();

            Level* next;

            // Image bounding box
            double left;
            double bottom;
            double right;
            double top;

            // Step-and-Repeat
            int    count_x, count_y;
            double step_x , step_y;

            void set_name(const char* name);

            char* name; // null for default level
            bool  negative;
            bool  relative;
            bool  incremental;
            bool  multiquadrant;

            double X, Y, I, J;

            Unit          units;
            Exposure      exposure;
            Interpolation interpolation;

            void aperture_select(Aperture* aperture, unsigned line_number);

            void outline_begin(unsigned line_number);
            void outline_end  (unsigned line_number);

            void run(unsigned line_number);

            // Linked list of render commands
            // Memory freed automatically
            Render* render();

            // Forms a single area out of the various line and arc segments in the
            // layer, typically used to obtain a solid board from an outline.
            void convert_strokes_to_fills();
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

