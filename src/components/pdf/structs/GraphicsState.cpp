/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "pdf/structs/GraphicsState.h"
using namespace pdf::structs;
//------------------------------------------------------------------------------

using std::string;
//------------------------------------------------------------------------------

GraphicsState::GraphicsState():
    type("ExtGState")
{
    (*this)["Type"] = &type;
}
//------------------------------------------------------------------------------

void GraphicsState::set_alpha(double alpha)
{
    this->alpha.value = alpha;
    (*this)["ca"] = &this->alpha;
    (*this)["CA"] = &this->alpha;
}
//------------------------------------------------------------------------------

void GraphicsState::set_blend_mode(BlendMode blend_mode)
{
    switch(blend_mode){
        case BlendMode::Normal:     this->blend_mode.value = "Normal";     break;
        case BlendMode::Multiply:   this->blend_mode.value = "Multiply";   break;
        case BlendMode::Screen:     this->blend_mode.value = "Screen";     break;
        case BlendMode::Darken:     this->blend_mode.value = "Darken";     break;
        case BlendMode::Lighten:    this->blend_mode.value = "Lighten";    break;
        case BlendMode::ColorDodge: this->blend_mode.value = "ColorDodge"; break;
        case BlendMode::ColorBurn:  this->blend_mode.value = "ColorBurn";  break;
        case BlendMode::HardLight:  this->blend_mode.value = "HardLight";  break;
        case BlendMode::SoftLight:  this->blend_mode.value = "SoftLight";  break;
        case BlendMode::Overlay:    this->blend_mode.value = "Overlay";    break;
        case BlendMode::Difference: this->blend_mode.value = "Difference"; break;
        case BlendMode::Exclusion:  this->blend_mode.value = "Exclusion";  break;
        default:                    this->blend_mode.value = "Normal";     break;
    }
    (*this)["BM"] = &this->blend_mode;
}
//------------------------------------------------------------------------------

void GraphicsState::set_soft_mask(const objects::Indirect& form)
{
    soft_mask.set_form(form);
    (*this)["SMask"] = &soft_mask;
}
//------------------------------------------------------------------------------

void GraphicsState::set_transfer_function(const objects::Indirect& function)
{
    soft_mask.set_transfer_function(function);
    (*this)["SMask"] = &soft_mask;
}
//------------------------------------------------------------------------------

