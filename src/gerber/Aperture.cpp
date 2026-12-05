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

#include "Aperture.h"
using namespace gerber;
//------------------------------------------------------------------------------

#define pi 3.141592653589793238463
//------------------------------------------------------------------------------

Aperture::Aperture(){
    code = 0;
    type = tCircle;

    dimensionX = -1.0;
    dimensionY = -1.0;
    holeX      = -1.0;
    holeY      = -1.0;

    left   =  1e3;
    bottom =  1e3;
    right  = -1e3;
    top    = -1e3;

    sideCount = 0;
    rotation  = 0.0;

    renderList = 0;
    lastRender = 0;
}
//------------------------------------------------------------------------------

Aperture::~Aperture(){
    Render* temp;

    while(renderList){
        temp = renderList;
        renderList = renderList->next;
        delete temp;
    }
}
//------------------------------------------------------------------------------

void Aperture::circle(double d){
    type       = tCircle;
    dimensionX = d;

    left   = -d/2.0;
    bottom = -d/2.0;
    right  =  d/2.0;
    top    =  d/2.0;
}
//------------------------------------------------------------------------------

void Aperture::rectangle(double w, double h){
    type       = tRectangle;
    dimensionX = w;
    dimensionY = h;

    left   = -w/2.0;
    bottom = -h/2.0;
    right  =  w/2.0;
    top    =  h/2.0;
}
//------------------------------------------------------------------------------

void Aperture::obround(double w, double h){
    type       = tObround;
    dimensionX = w;
    dimensionY = h;

    left   = -w/2.0;
    bottom = -h/2.0;
    right  =  w/2.0;
    top    =  h/2.0;
}
//------------------------------------------------------------------------------

void Aperture::polygon(double w, int n, double a){
    type       = tPolygon;
    dimensionX = w;
    sideCount  = n;
    rotation   = a;

    left   = -w/2.0;
    bottom = -w/2.0;
    right  =  w/2.0;
    top    =  w/2.0;
}
//------------------------------------------------------------------------------

void Aperture::holeCircle(double d){
    holeX =  d;
    holeY = -1.0;
}
//------------------------------------------------------------------------------

void Aperture::holeRectangle(double w, double h){
    holeX = w;
    holeY = h;
}
//------------------------------------------------------------------------------

void Aperture::useMacro(
    Macro*  macro,
    double* modifiers,
    int     modifierCount
){
    Render* render;
    double x, y, l, b, r, t;
    double c, d, e; // Temporary variables

    x = y = 0.0;

    type       = tMacro;
    renderList =  macro->render(modifiers, modifierCount);

    // Calculate bounding box
    render = renderList;
    while(render){
        switch(render->command){
            case gcRectangle:
                l = render->X;
                b = render->Y;
                r = render->X + render->W;
                t = render->Y + render->H;
                x = l;
                y = b;
                break;

            case gcCircle:
                l = render->X - render->W/2.0;
                b = render->Y - render->W/2.0;
                r = render->X + render->W/2.0;
                t = render->Y + render->W/2.0;
                x = r;
                y = 0.0;
                break;

            case gcBeginLine:
                l = render->X;
                b = render->Y;
                r = render->X;
                t = render->Y;
                x = l;
                y = b;
                break;

            case gcLine:
                l = render->X;
                b = render->Y;
                r = render->X;
                t = render->Y;
                x = l;
                y = b;
                break;

            case gcArc:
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

        if(render == renderList){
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

bool Aperture::solidObround(){
    return(type == tObround && holeX < 0.0 && holeY < 0.0);
}
//------------------------------------------------------------------------------

bool Aperture::solidCircle(){
    return(type == tCircle && holeX < 0.0 && holeY < 0.0);
}
//------------------------------------------------------------------------------

bool Aperture::solidRectangle(){
    return(type == tRectangle && holeX < 0.0 && holeY < 0.0);
}
//------------------------------------------------------------------------------

void Aperture::add(Render* render){
    if(renderList){
        lastRender->next = render;
    }else{
        renderList = render;
    }
    lastRender = render;
}
//------------------------------------------------------------------------------

void Aperture::renderHole(){
    Render* render;

    if(holeX > 0.0){
        if(holeY < 0.0){
            render = new Render;
            render->command = gcBeginLine;
            render->X       = holeX/2.0;
            render->Y       = 0.0;
            add(render);

            render = new Render;
            render->command = gcArc;
            render->X       =    0.0;
            render->Y       =    0.0;
            render->A       = -360.0;
            add(render);

        }else{
            render = new Render;
            render->command = gcBeginLine;
            render->X       =  holeX/2.0;
            render->Y       = -holeY/2.0;
            add(render);

            render = new Render;
            render->command = gcLine;
            render->X       = -holeX/2.0;
            render->Y       = -holeY/2.0;
            add(render);

            render = new Render;
            render->command = gcLine;
            render->X       = -holeX/2.0;
            render->Y       =  holeY/2.0;
            add(render);

            render = new Render;
            render->command = gcLine;
            render->X       = holeX/2.0;
            render->Y       = holeY/2.0;
            add(render);

            render = new Render;
            render->command = gcClose;
            add(render);
        }
    }
}
//------------------------------------------------------------------------------

void Aperture::renderObround(){
    Render* render;

    double r, t;

    if(dimensionX > dimensionY){
        r = dimensionY/2.0;
        t = dimensionX/2.0 - r;

        render = new Render;
        render->command = gcBeginLine;
        render->X       =  t;
        render->Y       = -r;
        add(render);

        render = new Render;
        render->command = gcArc;
        render->X       =     t;
        render->Y       =   0.0;
        render->A       = 180.0;
        add(render);

        render = new Render;
        render->command = gcLine;
        render->X       = -t;
        render->Y       =  r;
        add(render);

        render = new Render;
        render->command = gcArc;
        render->X       =    -t;
        render->Y       =   0.0;
        render->A       = 180.0;
        add(render);

    }else{
        r = dimensionX/2.0;
        t = dimensionY/2.0 - r;

        render = new Render;
        render->command = gcBeginLine;
        render->X       = r;
        render->Y       = t;
        add(render);

        render = new Render;
        render->command = gcArc;
        render->X       =   0.0;
        render->Y       =     t;
        render->A       = 180.0;
        add(render);

        render = new Render;
        render->command = gcLine;
        render->X       = -r;
        render->Y       = -t;
        add(render);

        render = new Render;
        render->command = gcArc;
        render->X       =   0.0;
        render->Y       =    -t;
        render->A       = 180.0;
        add(render);
    }

    render = new Render;
    render->command = gcClose;
    add(render);

    renderHole();

    render = new Render;
    render->command = gcFill;
    add(render);
}
//------------------------------------------------------------------------------

void Aperture::renderCircle(){
    Render* render;

    render = new Render;
    render->command = gcCircle;
    render->X       = 0.0;
    render->Y       = 0.0;
    render->W       = dimensionX;
    add(render);

    renderHole();

    render = new Render;
    render->command = gcFill;
    add(render);
}
//------------------------------------------------------------------------------

void Aperture::renderPolygon(){
    double  r, a, da, rot, lim;
    Render* render;

    // Get Rotation in range [0; 360)
    while(rotation <    0.0) rotation += 360;
    while(rotation >= 360.0) rotation -= 360;

    r   = dimensionX/2.0;
    da  = 2.0*pi / sideCount;
    rot = rotation * pi/180.0;
    lim = 2.0*pi - da/2.0;

    render = new Render;
    render->command = gcBeginLine;
    render->X       = r*cos(rot);
    render->Y       = r*sin(rot);
    add(render);

    for(a = da; a < lim; a += da){
        render = new Render;
        render->command = gcLine;
        render->X       = r*cos(a+rot);
        render->Y       = r*sin(a+rot);
        add(render);
    }

    render = new Render;
    render->command = gcClose;
    add(render);

    renderHole();

    render = new Render;
    render->command = gcFill;
    add(render);
}
//------------------------------------------------------------------------------

void Aperture::renderRectangle(){
    Render* render;

    render = new Render;
    render->command = gcRectangle;
    render->X       = -dimensionX/2.0;
    render->Y       = -dimensionY/2.0;
    render->W       =  dimensionX;
    render->H       =  dimensionY;
    add(render);

    renderHole();

    render = new Render;
    render->command = gcFill;
    add(render);
}
//------------------------------------------------------------------------------

void Aperture::renderAperture(){
    switch(type){
        case tCircle:
            renderCircle();
            break;

        case tRectangle:
            renderRectangle();
            break;

        case tObround:
            renderObround();
            break;

        case tPolygon:
            renderPolygon();
            break;

        case tMacro:
        default:
            break;
    }
}
//------------------------------------------------------------------------------

Render* Aperture::render(){
    if(!renderList) renderAperture();
    return renderList;
}
//------------------------------------------------------------------------------
