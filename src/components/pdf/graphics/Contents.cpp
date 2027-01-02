/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "pdf/graphics/Contents.h"
using namespace pdf::graphics;
//------------------------------------------------------------------------------

#include <math.h>
#include <numbers>
#include <string>
#include <string_view>

#include "toolbox/FancyPrint.h"

#include "pdf/objects/Integer.h"
#include "pdf/objects/Name.h"
#include "pdf/objects/Real.h"

using std::string;
using std::string_view;

using std::numbers::pi;

using pdf::objects::Integer;
using pdf::objects::Name;
using pdf::objects::Real;
//------------------------------------------------------------------------------

Contents::Contents()
{
}
//------------------------------------------------------------------------------

void Contents::add_number(int i)
{
    stream += Integer(i).stringify() + ' ';
}
//------------------------------------------------------------------------------

void Contents::add_number(double d)
{
    stream += Real(d).stringify() + ' ';
}
//------------------------------------------------------------------------------

void Contents::add_name(const string_view name)
{
    stream += Name(string(name)).stringify() + ' ';
}
//------------------------------------------------------------------------------

void Contents::current_matrix(double a, double b, double c, double d, double e, double f)
{
    add_number(a);
    add_number(b);
    add_number(c);
    add_number(d);
    add_number(e);
    add_number(f);
    stream += "cm\n";
}
//------------------------------------------------------------------------------

void Contents::make_mm()
{
    scale(72.0/25.4);
}
//------------------------------------------------------------------------------

void Contents::make_cmyk()
{
    use_cmyk = true;
}
//------------------------------------------------------------------------------

void Contents::add(const string& contents)
{
    stream += contents;
}
//------------------------------------------------------------------------------

void Contents::push()
{
    stream += "q\n";
}
//------------------------------------------------------------------------------

void Contents::pop()
{
    stream += "Q\n";
}
//------------------------------------------------------------------------------

void Contents::scale(double factor)
{
    current_matrix(factor, 0, 0, factor, 0, 0);
}
//------------------------------------------------------------------------------

void Contents::translate(double x, double y)
{
    current_matrix(1, 0, 0, 1, x, y);
}
//------------------------------------------------------------------------------

void Contents::rotate(double angle)
{
    angle *= pi/180.0;
    current_matrix(cos(angle), sin(angle), -sin(angle), cos(angle), 0, 0);
}
//------------------------------------------------------------------------------

void Contents::line_width(double width)
{
    add_number(width);
    stream += "w\n";
}
//------------------------------------------------------------------------------

void Contents::line_cap(CapStyle style)
{
    add_number((int)style);
    stream += "J\n";
}
//------------------------------------------------------------------------------

void Contents::line_join(JoinStyle style)
{
    add_number((int)style);
    stream += "j\n";
}
//------------------------------------------------------------------------------

void Contents::line_style(double on, double off, double phase)
{
    stream += "[ ";
    add_number(on);
    add_number(off);
    stream += "] ";
    add_number(phase);
    stream += "d\n";
}
//------------------------------------------------------------------------------

void Contents::line_style(double* on, double* off, int count, double phase)
{
    stream += "[ ";
    for(int n = 0; n < count; n++){
        add_number(on [n]);
        add_number(off[n]);
    }
    stream += "] ";
    add_number(phase);
    stream += "d\n";
}
//------------------------------------------------------------------------------

// https://www.101computing.net/cmyk-to-rgb-conversion-algorithm/
static void rgb_to_cmyk(
    double  red , double  green  , double  blue,
    double& cyan, double& magenta, double& yellow, double& black
)
{
    double          max = red;
    if(max < green) max = green;
    if(max < blue ) max = blue;

    black = 1.0 - max;

    if(black == 1.0){
        cyan    = 0.0;
        magenta = 0.0;
        yellow  = 0.0;
    }
    else{
        cyan    = (1.0 - red   - black) / (1.0 - black);
        magenta = (1.0 - green - black) / (1.0 - black);
        yellow  = (1.0 - blue  - black) / (1.0 - black);
    }
}
//------------------------------------------------------------------------------

// https://www.101computing.net/cmyk-to-rgb-conversion-algorithm/
static void cmyk_to_rgb(
    double  cyan, double  magenta, double  yellow, double  black,
    double& red , double& green  , double& blue
)
{
    if(black == 1.0){
        red   = 0.0;
        green = 0.0;
        blue  = 0.0;
    }
    else{
        red   = (1.0 - cyan   ) * (1.0 - black);
        green = (1.0 - magenta) * (1.0 - black);
        blue  = (1.0 - yellow ) * (1.0 - black);
    }
}
//------------------------------------------------------------------------------

void Contents::stroke_colour(double grey)
{
    add_number(grey);
    stream += "G\n";
}
//------------------------------------------------------------------------------

void Contents::fill_colour(double grey)
{
    add_number(grey);
    stream += "g\n";
}
//------------------------------------------------------------------------------

void Contents::stroke_colour(double red, double green, double blue)
{
    if(use_cmyk){
        double c, m, y, k;
        rgb_to_cmyk(red, green, blue, c, m, y, k);
        stroke_colour(c, m, y, k);
        return;
    }
    add_number(red);
    add_number(green);
    add_number(blue);
    stream += "RG\n";
}
//------------------------------------------------------------------------------

void Contents::fill_colour(double red, double green, double blue)
{
    if(use_cmyk){
        double c, m, y, k;
        rgb_to_cmyk(red, green, blue, c, m, y, k);
        fill_colour(c, m, y, k);
        return;
    }
    add_number(red);
    add_number(green);
    add_number(blue);
    stream += "rg\n";
}
//------------------------------------------------------------------------------

void Contents::stroke_colour(double cyan, double magenta, double yellow, double black)
{
    if(!use_cmyk){
        double r, g, b;
        cmyk_to_rgb(cyan, magenta, yellow, black, r, g, b);
        stroke_colour(r, g, b);
        return;
    }
    add_number(cyan);
    add_number(magenta);
    add_number(yellow);
    add_number(black);
    stream += "K\n";
}
//------------------------------------------------------------------------------

void Contents::fill_colour(double cyan, double magenta, double yellow, double black)
{
    if(!use_cmyk){
        double r, g, b;
        cmyk_to_rgb(cyan, magenta, yellow, black, r, g, b);
        fill_colour(r, g, b);
        return;
    }
    add_number(cyan);
    add_number(magenta);
    add_number(yellow);
    add_number(black);
    stream += "k\n";
}
//------------------------------------------------------------------------------

// Finds the bezier control points for a best fit to an arc centered at (0, 0)
static void find_control_points(
    double  x1, double  y1, // Start point
    double  a ,             // Angle
    double& x2, double& y2, // Control point 1
    double& x3, double& y3, // Control point 2
    double& x4, double& y4  // End point
)
{
    double r;      // Radius
    double x5, y5; // Midpoint on arc
    double x6, y6; // Intersection of tangents
    double a1, a4, a5;
    double b, t, t1, t2;
    double e, de, dt, rb, xb, yb;

    a *= pi/180.0;
    b  = a/2.0;

    r  = sqrt (y1*y1 + x1*x1);
    a1 = atan2(y1    , x1);

    a4 = a1 + a;
    x4 = r*cos(a4);
    y4 = r*sin(a4);

    a5 = a1 + b;
    x5 = r*cos(a5);
    y5 = r*sin(a5);

    b  = cos(b);
    x6 = x5/b;
    y6 = y5/b;

    // Best extimate
    t1 = 6*x6 - 3*x1 - 3*x4;
    t2 = 6*y6 - 3*y1 - 3*y4;
    if(fabs(t1) > fabs(t2)){
        t = (8*x5 - 4*x1 - 4*x4)/t1;
    }
    else{
        t = (8*y5 - 4*y1 - 4*y4)/t2;
    }

    // Newton-Raphson to fit B(1/3) to the circle
    r  = r*r;

    dt = 1e-3;
    t2 = 1.0/3.0; // Fitting B(1/3) to the circle is close enough to the
    t1 = 1.0-t2;  // optimum solution.

    x2 = (1.0-t)*x1 + t*x6;
    y2 = (1.0-t)*y1 + t*y6;
    x3 = (1.0-t)*x4 + t*x6;
    y3 = (1.0-t)*y4 + t*y6;
    xb = t1*t1*t1*x1 + 3.0*t1*t1*t2*x2 + 3.0*t1*t2*t2*x3 + t2*t2*t2*x4;
    yb = t1*t1*t1*y1 + 3.0*t1*t1*t2*y2 + 3.0*t1*t2*t2*y3 + t2*t2*t2*y4;
    rb = xb*xb + yb*yb;
    e  = rb - r;
    while(e > 1e-12){
        x2 = (1.0-(t+dt))*x1 + (t+dt)*x6;
        y2 = (1.0-(t+dt))*y1 + (t+dt)*y6;
        x3 = (1.0-(t+dt))*x4 + (t+dt)*x6;
        y3 = (1.0-(t+dt))*y4 + (t+dt)*y6;
        xb = t1*t1*t1*x1 + 3.0*t1*t1*t2*x2 + 3.0*t1*t2*t2*x3 + t2*t2*t2*x4;
        yb = t1*t1*t1*y1 + 3.0*t1*t1*t2*y2 + 3.0*t1*t2*t2*y3 + t2*t2*t2*y4;
        rb = xb*xb + yb*yb;
        de = (rb - r - e)/dt;

        t -= e/de; // Newton-Raphson

        x2 = (1.0-t)*x1 + t*x6;
        y2 = (1.0-t)*y1 + t*y6;
        x3 = (1.0-t)*x4 + t*x6;
        y3 = (1.0-t)*y4 + t*y6;
        xb = t1*t1*t1*x1 + 3.0*t1*t1*t2*x2 + 3.0*t1*t2*t2*x3 + t2*t2*t2*x4;
        yb = t1*t1*t1*y1 + 3.0*t1*t1*t2*y2 + 3.0*t1*t2*t2*y3 + t2*t2*t2*y4;
        rb = xb*xb + yb*yb;
        e  = rb - r;
    }
}
//------------------------------------------------------------------------------

void Contents::use_pattern(const string& name)
{
    add_name("Pattern");
    stream += "cs\n";

    add_name(name);
    stream += "scn\n";
}
//------------------------------------------------------------------------------

void Contents::move(double x, double y)
{
    add_number(x);
    add_number(y);
    stream += "m\n";

    current.x = x;
    current.y = y;
}
//------------------------------------------------------------------------------

void Contents::line(double x, double y)
{
    add_number(x);
    add_number(y);
    stream += "l\n";

    current.x = x;
    current.y = y;
}
//------------------------------------------------------------------------------

void Contents::rectangle(double x, double y, double w, double h)
{
    add_number(x);
    add_number(y);
    add_number(w);
    add_number(h);
    stream += "re\n";

    current.x = x;
    current.y = y;
}
//------------------------------------------------------------------------------

void Contents::bezier(
    double c1x, double c1y,
    double c2x, double c2y,
    double   x, double   y
)
{
    add_number(c1x);
    add_number(c1y);
    add_number(c2x);
    add_number(c2y);
    add_number(x);
    add_number(y);
    stream += "c\n";

    current.x = x;
    current.y = y;
}
//------------------------------------------------------------------------------

void Contents::arc_to(double x, double y, double a, double ex, double ey)
{
    double x1, y1; // Bezier Control 1
    double x2, y2; // Bezier Control 2
    double x3, y3; // End

    if(fabs(current.x-x) < 1e-15 && fabs(current.y-y) < 1e-15) return;

    if(fabs(a) > 45.001){ // Slightly large so that the circle has 4 segments
        a /= 2.0;
        arc   (x, y, a);
        arc_to(x, y, a, ex, ey);
        return;
    }

    find_control_points(current.x-x, current.y-y, a, x1, y1, x2, y2, x3, y3);

    static bool once = false;
    if(!once){
        if(fabs(ex - (x+x3)) > 100e-9 || fabs(ey - (y+y3)) > 100e-9)
            warning("Calculated and forced arc endpoints do not align\n");
        once = true;
    }

    bezier(x+x1, y+y1, x+x2, y+y2, ex, ey);
}
//------------------------------------------------------------------------------

void Contents::arc(double x, double y, double a)
{
    double x1, y1; // Bezier Control 1
    double x2, y2; // Bezier Control 2
    double x3, y3; // End

    if(fabs(current.x-x) < 1e-15 && fabs(current.y-y) < 1e-15) return;

    if(fabs(a) > 45.001){ // Slightly large so that the circle has 4 segments
        a /= 2.0;
        arc(x, y, a);
        arc(x, y, a);
        return;
    }

    find_control_points(current.x-x, current.y-y, a, x1, y1, x2, y2, x3, y3);

    bezier(x+x1, y+y1, x+x2, y+y2, x+x3, y+y3);
}
//------------------------------------------------------------------------------

void Contents::circle(double x, double y, double r)
{
    move(x+r, y     );
    arc (x  , y, 360);
}
//------------------------------------------------------------------------------

void Contents::ellipse(double x, double y, double rx, double ry)
{
    double x1, y1; // Bezier Control 1
    double x2, y2; // Bezier Control 2
    double x3, y3; // End

    const double aspect = ry/rx;

    move(x+rx, y);

    find_control_points(rx, 0, 90, x1, y1, x2, y2, x3, y3);
    bezier(x+x1, y+y1*aspect, x+x2, y+y2*aspect, x, y+ry);

    find_control_points(0, rx, 90, x1, y1, x2, y2, x3, y3);
    bezier(x+x1, y+y1*aspect, x+x2, y+y2*aspect, x-rx, y);

    find_control_points(-rx, 0, 90, x1, y1, x2, y2, x3, y3);
    bezier(x+x1, y+y1*aspect, x+x2, y+y2*aspect, x, y-ry);

    find_control_points(0, -rx, 90, x1, y1, x2, y2, x3, y3);
    bezier(x+x1, y+y1*aspect, x+x2, y+y2*aspect, x+rx, y);
}
//------------------------------------------------------------------------------

void Contents::close()
{
    stream += "h\n";
}
//------------------------------------------------------------------------------

void Contents::stroke()
{
    stream += "S\n";
}
//------------------------------------------------------------------------------

void Contents::fill()
{
    stream += "f\n";
}
//------------------------------------------------------------------------------

void Contents::fill_even_odd()
{
    stream += "f*\n";
}
//------------------------------------------------------------------------------

void Contents::fill_stroke()
{
    stream += "B\n";
}
//------------------------------------------------------------------------------

void Contents::clip()
{
    stream += "W* n\n";
}
//------------------------------------------------------------------------------

void Contents::graphics_state(const string& name){
    add_name(name);
    stream += "gs\n";
}
//------------------------------------------------------------------------------

void Contents::form(const string& name){
    add_name(name);
    stream += "Do\n";
}
//------------------------------------------------------------------------------

