/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "Job.h"
//------------------------------------------------------------------------------

#include <math.h>

using std::string;
//------------------------------------------------------------------------------

bool Job::Colour::operator== (Colour& colour)
{
    if(use_cmyk){
        return C == colour.C &&
               M == colour.M &&
               Y == colour.Y &&
               K == colour.K &&
               A == colour.A;
    }else{
        return R == colour.R &&
               G == colour.G &&
               B == colour.B &&
               A == colour.A;
    }
}
//------------------------------------------------------------------------------

static string operator+=(string& result, bool value)
{
    return result += value ? "true" : "false";
}
//------------------------------------------------------------------------------

static string operator+=(string& result, Job::PageSize value)
{
    switch(value){
        case Job::PageSize::Default: return result += "Default";
        case Job::PageSize::Tight:   return result += "Tight";
        case Job::PageSize::Extents: return result += "Extents";
        case Job::PageSize::A3:      return result += "A3";
        case Job::PageSize::A4:      return result += "A4";
        case Job::PageSize::Letter:  return result += "Letter";
        default: return "Unknown";
    }
}
//------------------------------------------------------------------------------

static string operator+=(string& result, Job::Orientation value)
{
    switch(value){
        case Job::Orientation::Default:   return result += "Default";
        case Job::Orientation::Auto:      return result += "Auto";
        case Job::Orientation::Portrait:  return result += "Portrait";
        case Job::Orientation::Landscape: return result += "Landscape";
        default: return "Unknown";
    }
}
//------------------------------------------------------------------------------

static string operator+=(string& result, Job::Operation value)
{
    switch(value){
        case Job::Operation::Normal:    return result += "Normal";
        case Job::Operation::Union:     return result += "Union";
        case Job::Operation::Intersect: return result += "Intersect";
        case Job::Operation::Subtract:  return result += "Subtract";
        default: return "Unknown";
    }
}
//------------------------------------------------------------------------------

static string operator+=(string& result, int value)
{
    char buffer[32];
    snprintf(buffer, 32, "%d", value);
    return result += buffer;
}
//------------------------------------------------------------------------------

static string operator+=(string& result, Job::Colour value)
{
    if(value.use_cmyk){
        result += "CMYK: [ ";
        result += (int)round(value.C*100.0); result += ", ";
        result += (int)round(value.M*100.0); result += ", ";
        result += (int)round(value.Y*100.0); result += ", ";
        result += (int)round(value.K*100.0); result += " ]; A = ";
        result += (int)round(value.A*100.0);
    }else{
        result += "RGB: [ ";
        result += (int)round(value.R*255); result += ", ";
        result += (int)round(value.G*255); result += ", ";
        result += (int)round(value.B*255); result += " ]; A = ";
        result += (int)round(value.A*255);
    }
    return result;
}
//------------------------------------------------------------------------------

string Job::stringify()
{
    string result;

    result +=   "silent_exit:       "; result += silent_exit;
    result += "\nwarnings:          "; result += warnings;
    result += "\noutput:            "; result += output;
    result += "\ncmyk:              "; result += cmyk;
    result += "\nname_is_filename:  "; result += name_is_filename;
    result += "\npage_size:         "; result += page_size;
    result += "\norientation:       "; result += orientation;
    result += "\nscale_to_fit:      "; result += scale_to_fit;

    result += "\nlayers:";
    for(auto& [key, make_list]: layers){
        result += "\n  - name: "; result += key;
        result += "\n    make:";
        for(auto& item: make_list){
            result += "\n    - operation:    "; result += item.operation;
            result += "\n      filename:     "; result += item.filename;
            result += "\n      fill:         "; result += item.fill;
            result += "\n      negative:     "; result += item.negative;
        }
    }

    result += "\npages:";
    for(auto& page: pages){
        result += "\n  - name:         "; result += page.name;
        result += "\n    page_size:    "; result += page.page_size;
        result += "\n    orientation:  "; result += page.orientation;
        result += "\n    scale_to_fit: "; result += page.scale_to_fit;
        result += "\n    background:   "; result += page.background;
        result += "\n    mirror:       "; result += page.mirror;

        result += "\n    layers:";
        for(auto& layer: page.layers){
            result += "\n    - name:    "; result += layer.name;
            result += "\n      mirror:  "; result += layer.mirror;
            result += "\n      colour:  "; result += layer.colour;
            result += "\n      texture: "; result += layer.texture;
        }
    }
    return result;
}
//------------------------------------------------------------------------------
