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

#ifndef PDF_Dingbats_h
#define PDF_Dingbats_h
//------------------------------------------------------------------------------

namespace pdf {
    enum class DingbatsFont {
        Space /*----------------------------------------------*/ = 0x20,

        ScissorsUpperBlade /*---------------------------------*/ = 0x21,
        ScissorsBlack /*--------------------------------------*/ = 0x22,
        ScissorsLowerBlade /*---------------------------------*/ = 0x23,
        ScissorsWhite /*--------------------------------------*/ = 0x24,

        TelephoneBlack /*-------------------------------------*/ = 0x25,
        TelephoneLocationSign /*------------------------------*/ = 0x26,

        TapeDrive /*------------------------------------------*/ = 0x27,
        Aeroplane /*------------------------------------------*/ = 0x28,
        Envelope /*-------------------------------------------*/ = 0x29,

        HandBlackRightPointingIndex /*------------------------*/ = 0x2A,
        HandWhiteRightPointingIndex /*------------------------*/ = 0x2B,
        HandVictory /*----------------------------------------*/ = 0x2C,
        HandWriting /*----------------------------------------*/ = 0x2D,

        PencilLowerRight /*-----------------------------------*/ = 0x2E,
        Pencil /*---------------------------------------------*/ = 0x2F,
        PencilUpperRight /*-----------------------------------*/ = 0x30,

        NibWhite /*-------------------------------------------*/ = 0x31,
        NibBlack /*-------------------------------------------*/ = 0x32,

        MarkCheck /*------------------------------------------*/ = 0x33,
        MarkCheckHeavy /*-------------------------------------*/ = 0x34,

        MultiplicationX /*------------------------------------*/ = 0x35,
        MultiplicationXHeavy /*-------------------------------*/ = 0x36,

        Ballot /*---------------------------------------------*/ = 0x37,
        BallotHeavy /*----------------------------------------*/ = 0x38,

        CrossOutlinedGreek /*---------------------------------*/ = 0x39,
        CrossHeavyGreek /*------------------------------------*/ = 0x3A,
        CrossOpenCentre /*------------------------------------*/ = 0x3B,
        CrossHeavyOpenCentre /*-------------------------------*/ = 0x3C,
        CrossLatin /*-----------------------------------------*/ = 0x3D,
        CrossShadowedWhiteLatin /*----------------------------*/ = 0x3E,
        CrossOutlinedLatin /*---------------------------------*/ = 0x3F,
        CrossMaltese /*---------------------------------------*/ = 0x40,

        StarOfDavid /*----------------------------------------*/ = 0x41,

        AsteriskFourTeardropSpoked /*-------------------------*/ = 0x42,
        AsteriskFourBalloonSpoked /*--------------------------*/ = 0x43,
        AsteriskHeavyFourBalloonSpoked /*---------------------*/ = 0x44,
        AsteriskFourClubSpoked /*-----------------------------*/ = 0x45,
        AsteriskHeavy /*--------------------------------------*/ = 0x51,
        AsteriskOpenCentre /*---------------------------------*/ = 0x52,
        AsteriskEightSpoked /*--------------------------------*/ = 0x53,
        AsteriskSixteenPointed /*-----------------------------*/ = 0x5A,
        AsteriskTeardropSpoked /*-----------------------------*/ = 0x5B,
        AsteriskOpenCentreTeardropSpoked /*-------------------*/ = 0x5C,
        AsteriskHeavyTeardropSpoked /*------------------------*/ = 0x5D,
        AsteriskHeavyTeardropSpokedPinwheel /*----------------*/ = 0x63,
        AsteriskBalloonSpoked /*------------------------------*/ = 0x69,
        AsteriskEightTeardropSpokedPropeller /*---------------*/ = 0x6A,
        AsteriskHeavyEightTeardropSpokedPropeller /*----------*/ = 0x6B,

        StarBlackFourPointed /*-------------------------------*/ = 0x46,
        StarWhiteFourPointed /*-------------------------------*/ = 0x47,
        StarBlack /*------------------------------------------*/ = 0x48,
        StarStressOutlinedWhite /*----------------------------*/ = 0x49,
        StarCircledWhite /*-----------------------------------*/ = 0x4A,
        StarOpenCentreBlack /*--------------------------------*/ = 0x4B,
        StarBlackCentreWhite /*-------------------------------*/ = 0x4C,
        StarOutlinedBlack /*----------------------------------*/ = 0x4D,
        StarHeavyOutlinedBlack /*-----------------------------*/ = 0x4E,
        StarPinwheel /*---------------------------------------*/ = 0x4F,
        StarShadowedWhite /*----------------------------------*/ = 0x50,
        StarEightPointedBlack /*------------------------------*/ = 0x54,
        StarEightPointedPinwheel /*---------------------------*/ = 0x55,
        StarSixPointedBlack /*--------------------------------*/ = 0x56,
        StarEightPointedRectilinearBlack /*-------------------*/ = 0x57,
        StarHeavyEightPointedRectilinearBlack /*--------------*/ = 0x58,
        StarTwelvePointedBlack /*-----------------------------*/ = 0x59,

        FloretteSixPetalledBlackAndWhite /*-------------------*/ = 0x5E,
        FloretteBlack /*--------------------------------------*/ = 0x5F,
        FloretteWhite /*--------------------------------------*/ = 0x60,
        FloretteEightPetalledOutlinedBlack /*-----------------*/ = 0x61,

        StarCircledOpenCentreEightPointed /*------------------*/ = 0x62,

        Snowflake /*------------------------------------------*/ = 0x64,
        SnowflakeTightTrifoliate /*---------------------------*/ = 0x65,
        SnowflakeChevronHeavy /*------------------------------*/ = 0x66,

        Sparkle /*--------------------------------------------*/ = 0x67,
        SparkleHeavy /*---------------------------------------*/ = 0x68,

        CircleBlack /*----------------------------------------*/ = 0x6C,
        CircleShadowedWhite /*--------------------------------*/ = 0x6D,
        CircleRightHalfBlack /*-------------------------------*/ = 0x77,

        SquareBlack /*----------------------------------------*/ = 0x6E,
        SquareLowerRightDropShadowedWhite /*------------------*/ = 0x6F,
        SquareUpperRightDropShadowedWhite /*------------------*/ = 0x70,
        SquareLowerRightShadowedWhite /*----------------------*/ = 0x71,
        SquareUpperRightShadowedWhite /*----------------------*/ = 0x72,

        TriangleBlackUpPointing /*----------------------------*/ = 0x73,
        TriangleBlackDownPointing /*--------------------------*/ = 0x74,

        DiamondBlack /*---------------------------------------*/ = 0x75,
        DiamondBlackMinusWhiteX /*----------------------------*/ = 0x76,

        BarLightVertical /*-----------------------------------*/ = 0x78,
        BarMediumVertical /*----------------------------------*/ = 0x79,
        BarHeavyVertical /*-----------------------------------*/ = 0x7A,

        QuotationHeavySingleTurned /*-------------------------*/ = 0x7B,
        QuotationHeavySingle /*-------------------------------*/ = 0x7C,
        QuotationHeavyDoubleTurned /*-------------------------*/ = 0x7D,
        QuotationHeavyDouble /*-------------------------------*/ = 0x7E,

        ParenthesisMediumLeft /*------------------------------*/ = 0x80,
        ParenthesisMediumRight /*-----------------------------*/ = 0x81,
        ParenthesisMediumFlattenedLeft /*---------------------*/ = 0x82,
        ParenthesisMediumFlattenedRight /*--------------------*/ = 0x83,

        BracketMediumLeftPointingAngle /*---------------------*/ = 0x84,
        BracketMediumRightPointingAngle /*--------------------*/ = 0x85,
        BracketHeavyLeftPointingAngleQuotation /*-------------*/ = 0x86,
        BracketHeavyRightPointingAngleQuotation /*------------*/ = 0x87,
        BracketHeavyLeftPointingAngle /*----------------------*/ = 0x88,
        BracketHeavyRightPointingAngle /*---------------------*/ = 0x89,
        BracketLightLeftTortoiseShell /*----------------------*/ = 0x8A,
        BracketLightRightTortoiseShell /*---------------------*/ = 0x8B,
        BracketMediumLeftCurly /*-----------------------------*/ = 0x8C,
        BracketMediumRightCurly /*----------------------------*/ = 0x8D,

        ParagraphSignCurvedStem /*----------------------------*/ = 0xA1,
        ExclamationHeavy /*-----------------------------------*/ = 0xA2,
        ExclamationHeavyHeart /*------------------------------*/ = 0xA3,

        HeartHeavyBlack /*------------------------------------*/ = 0xA4,
        HeartHeavyBlackRotated /*-----------------------------*/ = 0xA5,
        HeartFloral /*----------------------------------------*/ = 0xA6,
        HeartRotatedFloral /*---------------------------------*/ = 0xA7,

        SuitBlackClub /*--------------------------------------*/ = 0xA8,
        SuitBlackDiamond /*-----------------------------------*/ = 0xA9,
        SuitBlackHeart /*-------------------------------------*/ = 0xAA,
        SuitBlackSpade /*-------------------------------------*/ = 0xAB,

        Circled1 /*-------------------------------------------*/ = 0xAC,
        Circled2 /*-------------------------------------------*/ = 0xAD,
        Circled3 /*-------------------------------------------*/ = 0xAE,
        Circled4 /*-------------------------------------------*/ = 0xAF,
        Circled5 /*-------------------------------------------*/ = 0xB0,
        Circled6 /*-------------------------------------------*/ = 0xB1,
        Circled7 /*-------------------------------------------*/ = 0xB2,
        Circled8 /*-------------------------------------------*/ = 0xB3,
        Circled9 /*-------------------------------------------*/ = 0xB4,
        Circled10 /*------------------------------------------*/ = 0xB5,

        Circled1Negative /*-----------------------------------*/ = 0xB6,
        Circled2Negative /*-----------------------------------*/ = 0xB7,
        Circled3Negative /*-----------------------------------*/ = 0xB8,
        Circled4Negative /*-----------------------------------*/ = 0xB9,
        Circled5Negative /*-----------------------------------*/ = 0xBA,
        Circled6Negative /*-----------------------------------*/ = 0xBB,
        Circled7Negative /*-----------------------------------*/ = 0xBC,
        Circled8Negative /*-----------------------------------*/ = 0xBD,
        Circled9Negative /*-----------------------------------*/ = 0xBE,
        Circled10Negative /*----------------------------------*/ = 0xBF,

        Circled1SansSerif /*----------------------------------*/ = 0xC0,
        Circled2SansSerif /*----------------------------------*/ = 0xC1,
        Circled3SansSerif /*----------------------------------*/ = 0xC2,
        Circled4SansSerif /*----------------------------------*/ = 0xC3,
        Circled5SansSerif /*----------------------------------*/ = 0xC4,
        Circled6SansSerif /*----------------------------------*/ = 0xC5,
        Circled7SansSerif /*----------------------------------*/ = 0xC6,
        Circled8SansSerif /*----------------------------------*/ = 0xC7,
        Circled9SansSerif /*----------------------------------*/ = 0xC8,
        Circled10SansSerif /*---------------------------------*/ = 0xC9,

        Circled1NegativeSansSerif /*--------------------------*/ = 0xCA,
        Circled2NegativeSansSerif /*--------------------------*/ = 0xCB,
        Circled3NegativeSansSerif /*--------------------------*/ = 0xCC,
        Circled4NegativeSansSerif /*--------------------------*/ = 0xCD,
        Circled5NegativeSansSerif /*--------------------------*/ = 0xCE,
        Circled6NegativeSansSerif /*--------------------------*/ = 0xCF,
        Circled7NegativeSansSerif /*--------------------------*/ = 0xD0,
        Circled8NegativeSansSerif /*--------------------------*/ = 0xD1,
        Circled9NegativeSansSerif /*--------------------------*/ = 0xD2,
        Circled10NegativeSansSerif /*-------------------------*/ = 0xD3,

        ArrowHeavyWideHeadedRightwards /*---------------------*/ = 0xD4,
        ArrowRightwards /*------------------------------------*/ = 0xD5,
        ArrowLeftRight /*-------------------------------------*/ = 0xD6,
        ArrowUpDown /*----------------------------------------*/ = 0xD7,
        ArrowHeavySouthEast /*--------------------------------*/ = 0xD8,
        ArrowHeavyRightwards /*-------------------------------*/ = 0xD9,
        ArrowHeavyNorthEast /*--------------------------------*/ = 0xDA,
        ArrowDraftingPointRightwards /*-----------------------*/ = 0xDB,
        ArrowHeavyRoundTippedRightwards /*--------------------*/ = 0xDC,
        ArrowTriangleHeadedRightwards /*----------------------*/ = 0xDD,
        ArrowHeavyTriangleHeadedRightwards /*-----------------*/ = 0xDE,
        ArrowDashedTriangleHeadedRightwards /*----------------*/ = 0xDF,
        ArrowHeavyDashedTriangleHeadedRightwards /*-----------*/ = 0xE0,
        ArrowBlackRightwards /*-------------------------------*/ = 0xE1,
        ArrowHeavyBlackCurvedDownwardsAndRightwards              = 0xE5,
        ArrowHeavyBlackCurvedUpwardsAndRightwards                = 0xE6,
        ArrowSquatBlackRightwards /*--------------------------*/ = 0xE7,
        ArrowHeavyConcavePointedBlackRightwards /*------------*/ = 0xE8,
        ArrowRightShadedWhiteRightwards /*--------------------*/ = 0xE9,
        ArrowLeftShadedWhiteRightwards /*---------------------*/ = 0xEA,
        ArrowBackTiltedShadowedWhiteRightwards /*-------------*/ = 0xEB,
        ArrowFrontTiltedShadowedWhiteRightwards /*------------*/ = 0xEC,
        ArrowHeavyLowerRightShadowedWhiteRightwards              = 0xED,
        ArrowHeavyUpperRightShadowedWhiteRightwards              = 0xEE,
        ArrowNotchedLowerRightShadowedWhiteRightwards            = 0xEF,
        ArrowNotchedUpperRightShadowedWhiteRightwards            = 0xF1,
        ArrowCircledHeavyWhiteRightwards /*-------------------*/ = 0xF2,
        ArrowWhiteFeatheredRightwards /*----------------------*/ = 0xF3,
        ArrowBlackFeatheredSouthEast /*-----------------------*/ = 0xF4,
        ArrowBlackFeatheredRightwards /*----------------------*/ = 0xF5,
        ArrowBlackFeatheredNorthEast /*-----------------------*/ = 0xF6,
        ArrowHeavyBlackFeatheredSouthEast /*------------------*/ = 0xF7,
        ArrowHeavyBlackFeatheredRightwards /*-----------------*/ = 0xF8,
        ArrowHeavyBlackFeatheredNorthEast /*------------------*/ = 0xF9,
        ArrowTeardropBarbedRightwards /*----------------------*/ = 0xFA,
        ArrowHeavyTeardropShankedRightwards /*----------------*/ = 0xFB,
        ArrowWedgeTailedRightwards /*-------------------------*/ = 0xFC,
        ArrowHeavyWedgeTailedRightwards /*--------------------*/ = 0xFD,
        ArrowOpenOutlinedRightwards /*------------------------*/ = 0xFE,

        ArrowheadThreeDTopLightedRightwards /*----------------*/ = 0xE2,
        ArrowheadThreeDBottomLightedRightwards /*-------------*/ = 0xE3,
        ArrowheadBlackRightwards /*---------------------------*/ = 0xE4
    };
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------

