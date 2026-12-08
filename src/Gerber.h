//==============================================================================
// Copyright (C) John-Philip Taylor
// jpt13653903@gmail.com
//
// This file is part of a library.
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

#ifndef Gerber_h
#define Gerber_h
//------------------------------------------------------------------------------

#include <stdio.h>
#include <map>
//------------------------------------------------------------------------------

#include "toolbox/FileWrapper.h"
#include "toolbox/fancy_print_macros.h"

#include "gerber/Aperture.h"
#include "gerber/Level.h"
//------------------------------------------------------------------------------

class Gerber{
    private:
        toolbox::FileWrapper file;

        char*    buffer;
        unsigned length;
        unsigned index;
        unsigned line_number;

        gerber::Level* current_level;
        gerber::Level* last_level;
        int            levels_size; // Buffer size

        void add(gerber::Level* level);

        // Tokens
        void   white_space   ();
        bool   get_integer   (int*    integer);
        bool   get_float     (double* number);
        bool   get_coordinate(double* number, int integer, int decimal);
        bool   get_string    (char*   string);
        double get_mm        (double  number);

        // N Codes: Sequence numbers
        bool n_code();

        // G Codes: General functions
        bool g_code();

        // D Codes: Plot functions
        bool d_code();

        // M Codes: Miscellaneous functions
        bool m_code(bool* end_of_file);

        // Parameters Variables and Structures:
        struct Format{
            bool omit_trailing_zeroes;
            int  x_integer;
            int  x_decimal;
            int  y_integer;
            int  y_decimal;
        };
        Format format;
        bool   incremental;
        double offset_a, offset_b;
        double scale_a , scale_b;

        gerber::Unit units;

        std::map<int, gerber::Aperture*> apertures;

        // Macro structures
        struct MacroItem{
            gerber::Macro* macro;
            MacroItem*     next;

            MacroItem();
           ~MacroItem();
        };
        MacroItem* macros; //Macro Stack

        void           add      (gerber::Macro* macro);
        gerber::Macro* find_macro(const char*   name);

        bool start_of_level;

        // Directive Parameters
        bool axis_select     ();
        bool format_statement();
        bool mirror_image    ();
        bool mode            ();
        bool offset          ();
        bool scale_factor    ();

        // Unknown Parameters
        bool ic();

        // Image Parameters
        bool image_justify ();
        bool image_name    ();
        bool image_offset  ();
        bool image_polarity();
        bool image_rotation();
        bool plot_film     ();

        // Aperture Parameters
        bool add(gerber::Aperture* aperture);

        bool aperture_circle   (int code);
        bool aperture_rectangle(int code);
        bool aperture_obround  (int code);
        bool aperture_polygon  (int code);
        bool aperture_macro    (int code, const char* name);

        bool aperture_definition();
        bool aperture_macro     ();

        // Level-Specific Parameters
        bool knockout      ();
        bool level_name    ();
        bool level_polarity();
        bool step_and_repeat();

        // Miscellaneous Parameters
        bool include_file();

        // Attributes
        bool Attribute();

        bool parameter(char delimiter);

        // Root of the parser
        void set_bbox();

        bool get_gerber();

        void initialise();
        void cleanup   ();

    public:
        Gerber();
       ~Gerber();

        bool  negative; // Image Polarity
        char* name;     // Image Name

        gerber::Level* levels; // Linked list; Read this to get the levels, do not modify

        // Image bounding box
        double left;
        double bottom;
        double right;
        double top;

        void clear();
        bool load_gerber(const char* file_name);
};
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

