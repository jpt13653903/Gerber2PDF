/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef gerber_Parser_h
#define gerber_Parser_h
//------------------------------------------------------------------------------

#include "source/Parser.h"
#include "gerber/Processor.h"
//------------------------------------------------------------------------------

namespace gerber {
    class Parser: public source::Parser{
        private:
            bool enable_deprication_warnings = true;
            Processor processor;

            bool ignore_block();
            void ignore_parameter();

            bool end_parameter();

            bool input_code();

            bool axis_select();
            bool format_specification();
            bool mirror_image();
            bool mode_of_units();
            bool offset();
            bool scale_factor();

            bool image_justify();
            bool image_name();
            bool image_offset();
            bool image_polarity();
            bool image_rotation();
            bool plot_film();

            bool aperture_definition();
            bool aperture_macro();

            bool knockout();
            bool level_name();
            bool level_polarity();

            bool load_mirroring();
            bool load_rotation();
            bool load_scaling();

            bool aperture_block();
            bool step_and_repeat();

            bool include_file();

            bool attribute(Processor::Attribute& attribute);
            bool file_attribute();
            bool aperture_atribute();
            bool object_attribute();
            bool delete_attribute();

            bool parameter();
            bool n_code();
            bool g_code();
            bool d_code();
            bool m_code();
            bool coordinate();
            bool start() override;

        public:
            Parser(bool enable_deprication_warnings, const uint8_t* buffer);
            virtual ~Parser();

            bool parse();
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------


