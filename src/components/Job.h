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

