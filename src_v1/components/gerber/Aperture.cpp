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

#include "gerber/Aperture.h"
using namespace gerber;
//------------------------------------------------------------------------------

#include <math.h>
#include "gerber/Macro.h"
#include "gerber/Render.h"
//------------------------------------------------------------------------------

#define pi 3.141592653589793238463
//------------------------------------------------------------------------------

Aperture::Aperture(){
    code = 0;
    type = Type::Circle;

    dimension_x = -1.0;
    dimension_y = -1.0;
    hole_x      = -1.0;
    hole_y      = -1.0;

    left   =  1e3;
    bottom =  1e3;
    right  = -1e3;
    top    = -1e3;

    side_count = 0;
    rotation   = 0.0;

    render_list = 0;
    last_render = 0;
}
//------------------------------------------------------------------------------

Aperture::~Aperture(){
    Render* temp;

    while(render_list){
        temp = render_list;
        render_list = render_list->next;
        delete temp;
    }
}
//------------------------------------------------------------------------------

void Aperture::circle(double d){
    type        = Type::Circle;
    dimension_x = d;

    left   = -d/2.0;
    bottom = -d/2.0;
    right  =  d/2.0;
    top    =  d/2.0;
}
//------------------------------------------------------------------------------

void Aperture::rectangle(double w, double h){
    type        = Type::Rectangle;
    dimension_x = w;
    dimension_y = h;

    left   = -w/2.0;
    bottom = -h/2.0;
    right  =  w/2.0;
    top    =  h/2.0;
}
//------------------------------------------------------------------------------

void Aperture::obround(double w, double h){
    type        = Type::Obround;
    dimension_x = w;
    dimension_y = h;

    left   = -w/2.0;
    bottom = -h/2.0;
    right  =  w/2.0;
    top    =  h/2.0;
}
//------------------------------------------------------------------------------

void Aperture::polygon(double w, int n, double a){
    type        = Type::Polygon;
    dimension_x = w;
    side_count  = n;
    rotation    = a;

    left   = -w/2.0;
    bottom = -w/2.0;
    right  =  w/2.0;
    top    =  w/2.0;
}
//------------------------------------------------------------------------------

void Aperture::hole_circle(double d){
    hole_x =  d;
    hole_y = -1.0;
}
//------------------------------------------------------------------------------

void Aperture::hole_rectangle(double w, double h){
    hole_x = w;
    hole_y = h;
}
//------------------------------------------------------------------------------

void Aperture::use_macro(
    Macro*  macro,
    double* modifiers,
    int     modifier_count
){
    Render* render;
    double x, y, l, b, r, t;
    double c, d, e; // Temporary variables

    x = y = 0.0;

    type        = Type::Macro;
    render_list =  macro->render(modifiers, modifier_count);

    // Calculate bounding box
    render = render_list;
    while(render){
        switch(render->command){
            case Command::Rectangle:
                l = render->X;
                b = render->Y;
                r = render->X + render->W;
                t = render->Y + render->H;
                x = l;
                y = b;
                break;

            case Command::Circle:
                l = render->X - render->W/2.0;
                b = render->Y - render->W/2.0;
                r = render->X + render->W/2.0;
                t = render->Y + render->W/2.0;
                x = r;
                y = 0.0;
                break;

            case Command::BeginLine:
                l = render->X;
                b = render->Y;
                r = render->X;
                t = render->Y;
                x = l;
                y = b;
                break;

            case Command::Line:
                l = render->X;
                b = render->Y;
                r = render->X;
                t = render->Y;
                x = l;
                y = b;
                break;

            case Command::Arc:
                c = x - render->X;   // Start relative to center
                d = y - render->Y;   // End relative to center
                e = sqrt(c*c + d*d); // Radius
                c = atan2(d, c) + render->A * pi/180.0; // Angle of end point

                // Play safe and assume it is a full circle
                l = render->X - e;
                b = render->Y - e;
                r = render->X + e;
                t = render->Y + e;

                x = render->X + e*cos(c);
                y = render->Y + e*sin(c);
                break;

            default:
                l = r = x;
                b = t = y;
                break;
        }

        if(render == render_list){
            left   = l;
            bottom = b;
            right  = r;
            top    = t;
        }else{
            if(left   > l) left   = l;
            if(bottom > b) bottom = b;
            if(right  < r) right  = r;
            if(top    < t) top    = t;
        }

        render = render->next;
    }
}
//------------------------------------------------------------------------------

bool Aperture::solid_obround(){
    return(type == Type::Obround && hole_x < 0.0 && hole_y < 0.0);
}
//------------------------------------------------------------------------------

bool Aperture::solid_circle(){
    return(type == Type::Circle && hole_x < 0.0 && hole_y < 0.0);
}
//------------------------------------------------------------------------------

bool Aperture::solid_rectangle(){
    return(type == Type::Rectangle && hole_x < 0.0 && hole_y < 0.0);
}
//------------------------------------------------------------------------------

void Aperture::add(Render* render){
    if(render_list){
        last_render->next = render;
    }else{
        render_list = render;
    }
    last_render = render;
}
//------------------------------------------------------------------------------

void Aperture::render_hole(){
    Render* render;

    if(hole_x > 0.0){
        if(hole_y < 0.0){
            render = new Render;
            render->command = Command::BeginLine;
            render->X       = hole_x/2.0;
            render->Y       = 0.0;
            add(render);

            render = new Render;
            render->command = Command::Arc;
            render->X       =    0.0;
            render->Y       =    0.0;
            render->A       = -360.0;
            add(render);

        }else{
            render = new Render;
            render->command = Command::BeginLine;
            render->X       =  hole_x/2.0;
            render->Y       = -hole_y/2.0;
            add(render);

            render = new Render;
            render->command = Command::Line;
            render->X       = -hole_x/2.0;
            render->Y       = -hole_y/2.0;
            add(render);

            render = new Render;
            render->command = Command::Line;
            render->X       = -hole_x/2.0;
            render->Y       =  hole_y/2.0;
            add(render);

            render = new Render;
            render->command = Command::Line;
            render->X       = hole_x/2.0;
            render->Y       = hole_y/2.0;
            add(render);

            render = new Render;
            render->command = Command::Close;
            add(render);
        }
    }
}
//------------------------------------------------------------------------------

void Aperture::render_obround(){
    Render* render;

    double r, t;

    if(dimension_x > dimension_y){
        r = dimension_y/2.0;
        t = dimension_x/2.0 - r;

        render = new Render;
        render->command = Command::BeginLine;
        render->X       =  t;
        render->Y       = -r;
        add(render);

        render = new Render;
        render->command = Command::Arc;
        render->X       =     t;
        render->Y       =   0.0;
        render->A       = 180.0;
        add(render);

        render = new Render;
        render->command = Command::Line;
        render->X       = -t;
        render->Y       =  r;
        add(render);

        render = new Render;
        render->command = Command::Arc;
        render->X       =    -t;
        render->Y       =   0.0;
        render->A       = 180.0;
        add(render);

    }else{
        r = dimension_x/2.0;
        t = dimension_y/2.0 - r;

        render = new Render;
        render->command = Command::BeginLine;
        render->X       = r;
        render->Y       = t;
        add(render);

        render = new Render;
        render->command = Command::Arc;
        render->X       =   0.0;
        render->Y       =     t;
        render->A       = 180.0;
        add(render);

        render = new Render;
        render->command = Command::Line;
        render->X       = -r;
        render->Y       = -t;
        add(render);

        render = new Render;
        render->command = Command::Arc;
        render->X       =   0.0;
        render->Y       =    -t;
        render->A       = 180.0;
        add(render);
    }

    render = new Render;
    render->command = Command::Close;
    add(render);

    render_hole();

    render = new Render;
    render->command = Command::Fill;
    add(render);
}
//------------------------------------------------------------------------------

void Aperture::render_circle(){
    Render* render;

    render = new Render;
    render->command = Command::Circle;
    render->X       = 0.0;
    render->Y       = 0.0;
    render->W       = dimension_x;
    add(render);

    render_hole();

    render = new Render;
    render->command = Command::Fill;
    add(render);
}
//------------------------------------------------------------------------------

void Aperture::render_polygon(){
    double  r, a, da, rot, lim;
    Render* render;

    // Get Rotation in range [0; 360)
    while(rotation <    0.0) rotation += 360;
    while(rotation >= 360.0) rotation -= 360;

    r   = dimension_x/2.0;
    da  = 2.0*pi / side_count;
    rot = rotation * pi/180.0;
    lim = 2.0*pi - da/2.0;

    render = new Render;
    render->command = Command::BeginLine;
    render->X       = r*cos(rot);
    render->Y       = r*sin(rot);
    add(render);

    for(a = da; a < lim; a += da){
        render = new Render;
        render->command = Command::Line;
        render->X       = r*cos(a+rot);
        render->Y       = r*sin(a+rot);
        add(render);
    }

    render = new Render;
    render->command = Command::Close;
    add(render);

    render_hole();

    render = new Render;
    render->command = Command::Fill;
    add(render);
}
//------------------------------------------------------------------------------

void Aperture::render_rectangle(){
    Render* render;

    render = new Render;
    render->command = Command::Rectangle;
    render->X       = -dimension_x/2.0;
    render->Y       = -dimension_y/2.0;
    render->W       =  dimension_x;
    render->H       =  dimension_y;
    add(render);

    render_hole();

    render = new Render;
    render->command = Command::Fill;
    add(render);
}
//------------------------------------------------------------------------------

void Aperture::render_aperture(){
    switch(type){
        case Type::Circle:
            render_circle();
            break;

        case Type::Rectangle:
            render_rectangle();
            break;

        case Type::Obround:
            render_obround();
            break;

        case Type::Polygon:
            render_polygon();
            break;

        case Type::Macro:
        default:
            break;
    }
}
//------------------------------------------------------------------------------

Render* Aperture::render(){
    if(!render_list) render_aperture();
    return render_list;
}
//------------------------------------------------------------------------------
