//==============================================================================
// Copyright (C) John-Philip Taylor
// jpt13653903@gmail.com
//
// This file is part of a library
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

#ifndef PDF_Font_h
#define PDF_Font_h
//------------------------------------------------------------------------------

#include "Indirect.h"
#include "Dictionary.h"
#include "FontMetrics.h"
//------------------------------------------------------------------------------

// The standard 14 fonts
namespace pdf {
    class Font : public Indirect{
        public:
            enum class StandardFont{
                TimesRoman,
                TimesBold,
                TimesItalic,
                TimesBoldItalic,

                Helvetica,
                HelveticaBold,
                HelveticaOblique,
                HelveticaBoldOblique,

                Courier,
                CourierBold,
                CourierOblique,
                CourierBoldOblique,

                Symbol,
                ZapfDingbats,
            };

        private:
            bool winANSI;

        protected:
            Dictionary dictionary;

            Name type;
            Name subtype;
            Name baseFont;
            Name encoding;

            virtual void update();

        public:
            Name name; // Do not use the name directly

            Font(const char* name);

            // Load an AFM file into the Metrics for kerning to work
            FontMetrics metrics;

            void setFont   (StandardFont font);
            void setWinANSI(); // Also calls Metrics.SetWinANSI
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

