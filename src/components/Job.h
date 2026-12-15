/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef Job_h
#define Job_h
//------------------------------------------------------------------------------

#include <string>
#include <vector>
//------------------------------------------------------------------------------

struct Job{
    public: // Types
        enum class PageSize{
            Default = 0,
            Tight,
            Extents,
            A3,
            A4,
            Letter
        };

        enum class Orientation{
            Default = 0,
            Auto,
            Portrait,
            Landscape
        };

        struct Colour{
            bool use_cmyk = false;
            union{
                struct{ double R, G, B; };
                struct{ double C=0, M=0, Y=0, K=0; };
            };
            double A = 0;
            bool operator== (Colour& colour);
        };

        struct File{
            std::string file;
            Colour      colour           = {false, {{0, 0, 0}}, 1};
            bool        mirror           = false;
            bool        strokes_to_fills = false;
        };

        struct Page{
            std::string       name;
            PageSize          page_size    = PageSize::Default;
            Orientation       orientation  = Orientation::Default;
            bool              scale_to_fit = false; // false => use global
            Colour            background   = {false, {{1, 1, 1}}, 0};
            bool              mirror       = false;
            std::vector<File> combine;
        };
    //--------------------------------------------------------------------------

    public: // Members
        bool        silent_exit       = false;
        bool        warnings          = true;
        std::string output;
        bool        cmyk              = false;
        bool        name_is_filename  = false;
        PageSize    page_size         = PageSize::Tight;
        Orientation orientation       = Orientation::Auto;
        bool        scale_to_fit      = false;

        std::vector<Page> pages;
    //--------------------------------------------------------------------------

    public: // Methods
        std::string stringify();
};
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

