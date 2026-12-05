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

#ifdef NIX
    #include <unistd.h>
#endif
//------------------------------------------------------------------------------

#include <map>
#include <string>
//------------------------------------------------------------------------------

#include "PDF.h"
#include "Gerber.h"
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
        PageSize pageSize     = PageSize::Tight;
        PageSize nextPageSize = PageSize::Tight;

        enum class PageOrientation{
            Auto = 0,
            Portrait,
            Landscape
        };
        PageOrientation orientation     = PageOrientation::Auto;
        PageOrientation nextOrientation = PageOrientation::Auto;

        bool mirror  = false;
        bool combine = false;
        bool newPage = true;

        struct Colour{
            bool useCMYK = false;
            union{
                struct{ double R, G, B; };
                struct{ double C, M, Y, K; };
            };
            double A = 0;
            Colour();
            void operator=  (Colour& colour);
            bool operator== (Colour& colour);
        } light, dark;

        bool convertStrokesToFills = false;
        bool scaleToFit            = false;
        bool nextScaleToFit        = false;
        bool useCMYK               = false;
        bool nameIsFilename        = false;
    //--------------------------------------------------------------------------

    private: // Internal structures
        int opaqueCount = 0;
        struct OpaqueStack{
            pdf::Opaque* opaque;
            OpaqueStack* next;

            OpaqueStack(double value, int& opaqueCount);
           ~OpaqueStack();
        };
        OpaqueStack* opaqueStack = 0;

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
            bool       convertStrokesToFills = false;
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
            PageSize        pageSize    = PageSize::Tight;
            PageOrientation orientation = PageOrientation::Auto;
            bool            scaleToFit  = false;
            Page*           next;

            Page(Page* next, bool useCMYK);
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

        Aperture*  apertureStack   = 0;
        int        apertureCount   = 0;
        FormArray  apertures;
        pdf::Form* currentAperture = 0;

        pdf::Opaque* opaque;

        bool   negative       = false;
        bool   solidObround   = false;
        bool   solidCircle    = false;
        bool   solidRectangle = false;
        bool   outlinePath    = false;
        double lineWidth      = 0.0;
        double rectW          = 0.0; // Also obround width
        double rectH          = 0.0; // Also obround height
        double rectX          = 0.0;
        double rectY          = 0.0;
        int    code           = 0;

        int     pageCount     = 0;
        bool    thePageUsed   = false;
        double  thePageLeft   =  1e100;
        double  thePageBottom =  1e100;
        double  thePageRight  = -1e100;
        double  thePageTop    = -1e100;

        // PDF Variables and Structures
        pdf::Pages    pages;    // Single level page tree
        pdf::Outlines outlines; // Single level outline tree

        LevelForm* levelStack = 0;
        int        levelCount = 0;

        pdf::Page*     thePage     = 0; // Page on which to combine outputs
        pdf::Contents* theContents = 0; // Contents of ThePage
    //--------------------------------------------------------------------------

    private: // Functions
        void drawAperture(
            pdf::Contents*  contents,
            gerber::Render* render,
            double left,
            double bottom,
            double right,
            double top
        );
        void drawRectLine(
            pdf::Contents* contents,
            double x1, double y1, // Start
            double x2, double y2, // End
            double w , double h   // Rect Width; Height
        );
        int renderLayer(
            pdf::Form*     form,
            pdf::Contents* contents,
            gerber::Level* level
        );
        Layer* newLayer(
            const char* filename,
            bool        convertStrokesToFills,
            Colour&     light
        );
        Layer* findLayer(
            const char* filename,
            bool        convertStrokesToFills,
            Colour&     light
        );
        void setMediaBox(
            Page*  page,
            double left,  double bottom, double right, double top
        );
    //--------------------------------------------------------------------------

    public: // Functions
        Engine();
       ~Engine();

        // Call Run for each Gerber file in the list, then call Finish once
        int  run   (const char* fileName, const char* title);
        void finish(const char* outputFileName);
};
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------
