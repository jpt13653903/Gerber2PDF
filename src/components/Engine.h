//==============================================================================
// Copyright (C) John-Philip Taylor
// jpt13653903@gmail.com
//
// This file is part of Gerber2PDF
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

#ifndef Engine_h
#define Engine_h
//------------------------------------------------------------------------------

#include <map>
#include <string>
//------------------------------------------------------------------------------

#include "PDF.h"
#include "pdf/Contents.h"
#include "pdf/Form.h"
#include "pdf/Opaque.h"
#include "pdf/OutlineItems.h"
#include "pdf/Outlines.h"
#include "pdf/Page.h"
#include "pdf/Pages.h"

#include "gerber/Level.h"
#include "gerber/Render.h"
//------------------------------------------------------------------------------

struct Engine{
    public: // Externally-controlled mode
        enum class PageSize{
            Tight = 0,
            Extents,
            A3,
            A4,
            Letter
        };
        PageSize page_size      = PageSize::Tight;
        PageSize next_page_size = PageSize::Tight;

        enum class PageOrientation{
            Auto = 0,
            Portrait,
            Landscape
        };
        PageOrientation orientation      = PageOrientation::Auto;
        PageOrientation next_orientation = PageOrientation::Auto;

        bool mirror   = false;
        bool combine  = false;
        bool new_page = true;

        struct Colour{
            bool use_cmyk = false;
            union{
                struct{ double R, G, B; };
                struct{ double C, M, Y, K; };
            };
            double A = 0;
            Colour();
            void operator=  (Colour& colour);
            bool operator== (Colour& colour);
        } light, dark;

        bool convert_strokes_to_fills = false;
        bool scale_to_fit             = false;
        bool next_scale_to_fit        = false;
        bool use_cmyk                 = false;
        bool name_is_filename         = false;
    //--------------------------------------------------------------------------

    private: // Internal structures
        int opaque_count = 0;
        struct OpaqueStack{
            pdf::Opaque* opaque;
            OpaqueStack* next;

            OpaqueStack(double value, int& opaque_count);
           ~OpaqueStack();
        };
        OpaqueStack* opaque_stack = 0;

        struct Aperture{
            pdf::Form* aperture;
            Aperture*  next;
        };

        struct LevelForm{
            pdf::Form* level = 0;
            LevelForm* next  = 0;

            LevelForm();
           ~LevelForm();
        };

        struct Layer{
            char*      filename = 0;
            bool       convert_strokes_to_fills = false;
            Colour     light;
            pdf::Form* form = 0;
            Layer*     next = 0;

            bool        negative;
            double      left, bottom, right, top;
            std::string title;

            Layer();
           ~Layer();
        };
        Layer* layers = 0; // Stack of layer XObjects

        // These stacks keep track of objects to be deleted at the end
        struct Page{
            pdf::Page*      page;
            pdf::Contents*  contents;
            PageSize        page_size    = PageSize::Tight;
            PageOrientation orientation  = PageOrientation::Auto;
            bool            scale_to_fit = false;
            Page*           next;

            Page(Page* next, bool use_cmyk);
           ~Page();
        };
        Page* page = 0;

        struct Outline{
            pdf::OutlineItems* item;
            Outline*           next;

            Outline(Outline* next);
           ~Outline();
        };
        Outline* outline = 0;
    //--------------------------------------------------------------------------

    private: // Internal State
        PDF pdf;

        // Use an associative array because the Gerber apertures need not be contiguous
        typedef std::map<int, pdf::Form*> FormArray;

        Aperture*  aperture_stack   = 0;
        int        aperture_count   = 0;
        FormArray  apertures;
        pdf::Form* current_aperture = 0;

        pdf::Opaque* opaque;

        bool   negative        = false;
        bool   solid_obround   = false;
        bool   solid_circle    = false;
        bool   solid_rectangle = false;
        bool   outline_path    = false;
        double line_width      = 0.0;
        double rect_w          = 0.0; // Also obround width
        double rect_h          = 0.0; // Also obround height
        double rect_x          = 0.0;
        double rect_y          = 0.0;
        int    code            = 0;

        int     page_count      = 0;
        bool    the_page_used   = false;
        double  the_page_left   =  1e100;
        double  the_page_bottom =  1e100;
        double  the_page_right  = -1e100;
        double  the_page_top    = -1e100;

        // PDF Variables and Structures
        pdf::Pages    pages;    // Single level page tree
        pdf::Outlines outlines; // Single level outline tree

        LevelForm* level_stack = 0;
        int        level_count = 0;

        pdf::Page*     the_page     = 0; // Page on which to combine outputs
        pdf::Contents* the_contents = 0; // Contents of ThePage
    //--------------------------------------------------------------------------

    private: // Functions
        void draw_aperture(
            pdf::Contents*  contents,
            gerber::Render* render,
            double left,
            double bottom,
            double right,
            double top
        );
        void draw_rect_line(
            pdf::Contents* contents,
            double x1, double y1, // Start
            double x2, double y2, // End
            double w , double h   // Rect Width; Height
        );
        int render_layer(
            pdf::Form*     form,
            pdf::Contents* contents,
            gerber::Level* level
        );
        Layer* new_layer(
            const char* filename,
            bool        convert_strokes_to_fills,
            Colour&     light
        );
        Layer* find_layer(
            const char* filename,
            bool        convert_strokes_to_fills,
            Colour&     light
        );
        void set_media_box(
            Page*  page,
            double left,  double bottom, double right, double top
        );
    //--------------------------------------------------------------------------

    public: // Functions
        Engine();
       ~Engine();

        // Call Run for each Gerber file in the list, then call Finish once
        int  run   (const char* file_name, const char* title);
        void finish(const char* output_file_name);
};
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------
