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
#include "General.h"
#include "gerber/Globals.h"
#include "gerber/Enums.h"
#include "gerber/Render.h"
//------------------------------------------------------------------------------

namespace gerber {
    class Level{
        private: // Standard private members and functions
            Render* renderList; // Linked list of render commands
            Render* lastRender; // Last render command used for easy additions

            void    add   (Render*  render );
            Render* addNew(Command command);

            bool   path; // Busy with path definition
            bool   outlineFill;
            double pX, pY; // Previous point used for relative data
            double fX, fY; // First point of polygon

            double get_mm(double number);

            double getAngle(
                double x1, double y1, // Start, relative to center
                double x2, double y2  // End, relative to center
            );

            void move (unsigned lineNumber);
            void line ();
            void arc  ();
            void flash();

            Aperture* currentAperture;
        //----------------------------------------------------------------------

        private: // Specifically used by ConvertStrokesToFills()
            class Segment{
                private:
                    bool closed = false; // true => closed; false => maybe closed

                public:
                    Render*  commandList = 0;
                    Render*  lastCommand = 0;
                    Segment* prev        = 0;
                    Segment* next        = 0;

                    void add     (Render* command);
                    bool isClosed();
                    void reverse ();
                    void isolate ();
            };
            Segment* segmentList = 0;
            Segment* lastSegment = 0;

            Segment* findNeighbour(Segment* current);

            void newSegment     ();
            void extractSegments();
            void joinSegments   ();
            void addSegments    ();
        //----------------------------------------------------------------------

        public: // Public interface
            Level(Level* previousLevel, Unit units);
           ~Level();

            Level* next;

            // Image bounding box
            double left;
            double bottom;
            double right;
            double top;

            // Step-and-Repeat
            int    countX, countY;
            double stepX , stepY;

            void setName(const char* name);

            char* name; // null for default level
            bool  negative;
            bool  relative;
            bool  incremental;
            bool  multiquadrant;

            double X, Y, I, J;

            Unit          units;
            Exposure      exposure;
            Interpolation interpolation;

            void apertureSelect(Aperture* aperture, unsigned lineNumber);

            void outlineBegin(unsigned lineNumber);
            void outlineEnd  (unsigned lineNumber);

            void run(unsigned lineNumber);

            // Linked list of render commands
            // Memory freed automatically
            Render* render();

            // Forms a single area out of the various line and arc segments in the
            // layer, typically used to obtain a solid board from an outline.
            void convertStrokesToFills();
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

