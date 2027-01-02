/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#ifndef pdf_functions_Interpolation_h
#define pdf_functions_Interpolation_h
//------------------------------------------------------------------------------

#include "pdf/objects/Array.h"
#include "pdf/objects/Dictionary.h"
#include "pdf/objects/Integer.h"
#include "pdf/objects/Real.h"
//------------------------------------------------------------------------------

namespace pdf::functions{
    class Interpolation: public pdf::objects::Dictionary{
        private:
            objects::Integer type;

            objects::Real  domain_min;
            objects::Real  domain_max;
            objects::Array domain;

            objects::Real  c0;
            objects::Array c0_array;

            objects::Real  c1;
            objects::Array c1_array;

            objects::Real  N;

        public:
            Interpolation();
            Interpolation(double c0, double c1);
            Interpolation(double c0, double c1, double N);
            Interpolation(double domain_min, double domain_max, double c0, double c1, double N);
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

