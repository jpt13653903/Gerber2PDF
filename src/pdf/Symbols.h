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

#ifndef PDF_Symbols_h
#define PDF_Symbols_h
//------------------------------------------------------------------------------

namespace pdf {
    enum class SymbolFont {
        Space           = 0040,

        Exclamation     = 0041,
        Universal       = 0042,
        NumberSign      = 0043,
        Existential     = 0044,
        Percent         = 0045,
        Ampersand       = 0046,
        SuchThat        = 0047,
        ParenLeft       = 0050,
        ParenRight      = 0051,
        AsteriskMath    = 0052,
        Plus            = 0053,
        Comma           = 0054,
        Minus           = 0055,
        Period          = 0056,
        Slash           = 0057,
        Colon           = 0072,
        Semicolon       = 0073,
        Less            = 0074,
        Equal           = 0075,
        Greater         = 0076,
        Question        = 0077,
        Congruent       = 0100,
        BracketLeft     = 0133,
        Therefore       = 0134,
        BracketRight    = 0135,
        Perpendicular   = 0136,
        Underscore      = 0137,
        RadicalEx       = 0140,
        BraceLeft       = 0173,
        Bar             = 0174,
        BraceRight      = 0175,
        Similar         = 0176,

        Zero            = 0060,
        One             = 0061,
        Two             = 0062,
        Three           = 0063,
        Four            = 0064,
        Five            = 0065,
        Six             = 0066,
        Seven           = 0067,
        Eight           = 0070,
        Nine            = 0071,

        CapitalAlpha    = 0101,
        CapitalBeta     = 0102,
        CapitalChi      = 0103,
        CapitalDelta    = 0104,
        CapitalEpsilon  = 0105,
        CapitalPhi      = 0106,
        CapitalGamma    = 0107,
        CapitalEta      = 0110,
        CapitalIota     = 0111,
        SmallTheta1     = 0112,
        CapitalKappa    = 0113,
        CapitalLambda   = 0114,
        CapitalMu       = 0115,
        CapitalNu       = 0116,
        CapitalOmicron  = 0117,
        CapitalPi       = 0120,
        CapitalTheta    = 0121,
        CapitalRho      = 0122,
        CapitalSigma    = 0123,
        CapitalTau      = 0124,
        CapitalUpsilon1 = 0241,
        CapitalUpsilon  = 0125,
        CapitalOmega    = 0127,
        CapitalXi       = 0130,
        CapitalPsi      = 0131,
        CapitalZeta     = 0132,

        SmallAlpha      = 0141,
        SmallBeta       = 0142,
        SmallChi        = 0143,
        SmallDelta      = 0144,
        SmallEpsilon    = 0145,
        SmallPhi        = 0146,
        SmallGamma      = 0147,
        SmallEta        = 0150,
        SmallIota       = 0151,
        SmallPhi1       = 0152,
        SmallKappa      = 0153,
        SmallLambda     = 0154,
        SmallMu         = 0155,
        SmallNu         = 0156,
        SmallOmicron    = 0157,
        SmallPi         = 0160,
        SmallTheta      = 0161,
        SmallRho        = 0162,
        SmallSigma1     = 0126,
        SmallSigma      = 0163,
        SmallTau        = 0164,
        SmallUpsilon    = 0165,
        SmallOmega1     = 0166,
        SmallOmega      = 0167,
        SmallXi         = 0170,
        SmallPsi        = 0171,
        SmallZeta       = 0172,

        Euro            = 0240,
        Minute          = 0242,
        LessEqual       = 0243,
        Fraction        = 0244,
        Infinity        = 0245,
        Florin          = 0246,

        Club            = 0247,
        Diamond         = 0250,
        Heart           = 0251,
        Spade           = 0252,

        ArrowBoth       = 0253,
        ArrowLeft       = 0254,
        ArrowUp         = 0255,
        ArrowRight      = 0256,
        ArrowDown       = 0257,

        Degree          = 0260,
        PlusMinus       = 0261,
        Second          = 0262,
        GreaterEqual    = 0263,
        Multiply        = 0264,
        Proportional    = 0265,
        PartialDiff     = 0266,
        Bullet          = 0267,
        Divide          = 0270,
        NotEqual        = 0271,
        Equivalence     = 0272,
        ApproxEqual     = 0273,

        Ellipsis        = 0274,
        ArrowVertex     = 0275,
        ArrowHorizEx    = 0276,
        CarriageReturn  = 0277,

        Aleph           = 0300,
        IFraktur        = 0301,
        RFraktur        = 0302,
        Weierstrass     = 0303,

        CircleMultiply  = 0304,
        CirclePlus      = 0305,

        EmptySet        = 0306,
        Intersection    = 0307,
        Union           = 0310,
        ProperSuperset  = 0311,
        ReflexSuperset  = 0312,
        NotSubset       = 0313,
        ProperSubset    = 0314,
        ReflexSubset    = 0315,
        Element         = 0316,
        NotElement      = 0317,

        Angle           = 0320,
        Gradient        = 0321,

        RegisterSerif   = 0322,
        CopyrightSerif  = 0323,
        TrademarkSerif  = 0324,
        RegisterSans    = 0342,
        CopyrightSans   = 0343,
        TrademarkSans   = 0344,

        Product         = 0325,
        Radical         = 0326,
        DotMath         = 0327,
        Summation       = 0345,

        LogicalNot      = 0330,
        LogicalAnd      = 0331,
        LogicalOr       = 0332,

        ArrowDblBoth    = 0333,
        ArrowDblLeft    = 0334,
        ArrowDblUp      = 0335,
        ArrowDblRight   = 0336,
        ArrowDblDown    = 0337,

        Lozenge         = 0340,
        AngleLeft       = 0341,
        AngleRight      = 0361,

        ParenLeftTp     = 0346,
        ParenLeftEx     = 0347,
        ParenLeftBt     = 0350,
        ParenRightTp    = 0366,
        ParenRightEx    = 0367,
        ParenRightBt    = 0370,

        BracketLeftTp   = 0351,
        BracketLeftEx   = 0352,
        BracketLeftBt   = 0353,
        BracketRightTp  = 0371,
        BracketRightEx  = 0372,
        BracketRightBt  = 0373,

        BraceLeftTp     = 0354,
        BraceLeftMid    = 0355,
        BraceLeftBt     = 0356,
        BraceEx         = 0357,
        BraceRightTp    = 0374,
        BraceRightMid   = 0375,
        BraceRightBt    = 0376,

        Integral        = 0362,
        IntegralTp      = 0363,
        IntegralEx      = 0364,
        IntegralBt      = 0365
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

