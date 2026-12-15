/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_Font_h
#define pdf_Font_h
//------------------------------------------------------------------------------

#include "pdf/Indirect.h"
#include "pdf/Dictionary.h"
#include "pdf/FontMetrics.h"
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
            bool win_ansi;

        protected:
            Dictionary dictionary;

            Name type;
            Name subtype;
            Name base_font;
            Name encoding;

            virtual void update();

        public:
            Name name; // Do not use the name directly

            Font(const char* name);

            // Load an AFM file into the Metrics for kerning to work
            FontMetrics metrics;

            void set_font   (StandardFont font);
            void set_win_ansi(); // Also calls Metrics.SetWinANSI
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

