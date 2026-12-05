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

#include "FileWrapper.h"

#include "gerber/Aperture.h"
#include "gerber/Level.h"
//------------------------------------------------------------------------------

class Gerber{
    private:
        FileWrapper file;

        char*    buffer;
        unsigned length;
        unsigned index;
        unsigned lineNumber;

        gerber::Level* currentLevel;
        gerber::Level* lastLevel;
        int            levelsSize; // Buffer size

        void add(gerber::Level* level);

        // Tokens
        void   whiteSpace   ();
        bool   getInteger   (int*    integer);
        bool   getFloat     (double* number);
        bool   getCoordinate(double* number, int integer, int decimal);
        bool   getString    (char*   string);
        double get_mm       (double  number);

        // N Codes: Sequence numbers
        bool nCode();

        // G Codes: General functions
        bool gCode();

        // D Codes: Plot functions
        bool dCode();

        // M Codes: Miscellaneous functions
        bool mCode(bool* endOfFile);

        // Parameters Variables and Structures:
        struct Format{
            bool omitTrailingZeroes;
            int  xInteger;
            int  xDecimal;
            int  yInteger;
            int  yDecimal;
        };
        Format format;
        bool   incremental;
        double offsetA, offsetB;
        double scaleA , scaleB;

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
        gerber::Macro* findMacro(const char*    name);

        bool startOfLevel;

        // Directive Parameters
        bool axisSelect     ();
        bool formatStatement();
        bool mirrorImage    ();
        bool mode           ();
        bool offset         ();
        bool scaleFactor    ();

        // Unknown Parameters
        bool ic();

        // Image Parameters
        bool imageJustify ();
        bool imageName    ();
        bool imageOffset  ();
        bool imagePolarity();
        bool imageRotation();
        bool plotFilm     ();

        // Aperture Parameters
        bool add(gerber::Aperture* aperture);

        bool apertureCircle   (int code);
        bool apertureRectangle(int code);
        bool apertureObround  (int code);
        bool aperturePolygon  (int code);
        bool apertureMacro    (int code, const char* name);

        bool apertureDefinition();
        bool apertureMacro     ();

        // Level-Specific Parameters
        bool knockout     ();
        bool levelName    ();
        bool levelPolarity();
        bool stepAndRepeat();

        // Miscellaneous Parameters
        bool includeFile();

        // Attributes
        bool Attribute();

        bool parameter(char delimiter);

        // Root of the parser
        void setBBox();

        bool getGerber();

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
        bool loadGerber(const char* fileName);
};
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

