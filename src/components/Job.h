/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef Job_h
#define Job_h
//------------------------------------------------------------------------------

#include <map>
#include <memory>
#include <string>
#include <vector>

#include "Source.h"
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

        enum class Operation{
            Normal = 0,
            Union,
            Intersect,
            Subtract
        };

        struct MakeItem{
            Operation   operation = Operation::Normal;
            std::string filename;
            bool        fill     = false;
            bool        negative = false;
        };

        struct Layer{
            std::string name; // Key into `layers`
            bool        mirror = false;
            Colour      colour = {false, {{0, 0, 0}}, 1};
            std::string texture;
        };

        struct Page{
            std::string        name;
            bool               lighting     = false;
            PageSize           page_size    = PageSize::Default;
            Orientation        orientation  = Orientation::Default;
            bool               scale_to_fit = false; // false => use global
            Colour             background   = {false, {{1, 1, 1}}, 0};
            bool               mirror       = false;
            std::vector<Layer> layers;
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

        std::map<std::string, std::unique_ptr<Source>> files;
        std::map<std::string, std::vector<MakeItem>> layers;
        std::vector<Page> pages;
    //--------------------------------------------------------------------------

    public: // Methods
        std::string stringify();
};
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

