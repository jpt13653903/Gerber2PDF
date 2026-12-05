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

#include "Contents.h"
#include "Font.h"
#include "Form.h"
#include "Image.h"
using namespace pdf;
//------------------------------------------------------------------------------

#define pi 3.141592653589793238463
//------------------------------------------------------------------------------

Contents::Contents(bool useCMYK){
    this->useCMYK = useCMYK;

    currentFont = 0;
    fontSize    = 0;

    X = Y = 0;
}
//------------------------------------------------------------------------------

void Contents::push(){
    addLine("q");
}
//------------------------------------------------------------------------------

void Contents::pop(){
    addLine("Q");
}
//------------------------------------------------------------------------------

void Contents::opaque(Opaque* opaque){
    int l;
    char* buffer;

    l = opaque->name.getLength();
    buffer = new char[l+4];

    l = opaque->name.getOutput(buffer);

    buffer[l++] = ' ';
    buffer[l++] = 'g';
    buffer[l++] = 's';
    buffer[l++] = 0;

    addLine(buffer);

    delete[] buffer;
}
//------------------------------------------------------------------------------

void Contents::cm(
    double a, double b,
    double c, double d,
    double e, double f,
    bool append
){
    int l;
    char* buffer;
    Number na, nb, nc, nd, ne, nf;

    na = a;
    nb = b;
    nc = c;
    nd = d;
    ne = e;
    nf = f;

    l = na.getLength() + 1 +
        nb.getLength() + 1 +
        nc.getLength() + 1 +
        nd.getLength() + 1 +
        ne.getLength() + 1 +
        nf.getLength();
    buffer = new char[l+4];

    l  = na.getOutput(buffer);
    buffer[l++] = ' ';
    l += nb.getOutput(buffer+l);
    buffer[l++] = ' ';
    l += nc.getOutput(buffer+l);
    buffer[l++] = ' ';
    l += nd.getOutput(buffer+l);
    buffer[l++] = ' ';
    l += ne.getOutput(buffer+l);
    buffer[l++] = ' ';
    l += nf.getOutput(buffer+l);

    buffer[l++] = ' ';
    buffer[l++] = 'c';
    buffer[l++] = 'm';
    buffer[l++] = 0;

    if(append) addLine     (buffer);
    else       addLineFront(buffer);

    delete[] buffer;
}
//------------------------------------------------------------------------------

void Contents::use_mm(){
    scale(72.0/25.4, 72.0/25.4);
}
//------------------------------------------------------------------------------

void Contents::pretranslate(double x, double y){
    cm(1, 0, 0, 1, x, y, false);
}
//------------------------------------------------------------------------------

void Contents::translate(double x, double y){
    cm(1, 0, 0, 1, x, y);
}
//------------------------------------------------------------------------------

void Contents::prescale(double x, double y){
    cm(x, 0, 0, y, 0, 0, false);
}
//------------------------------------------------------------------------------

void Contents::scale(double x, double y){
    cm(x, 0, 0, y, 0, 0);
}
//------------------------------------------------------------------------------

void Contents::prerotate(double angle){
    angle *= pi/180.0;
    cm(cos(angle), sin(angle), -sin(angle), cos(angle), 0, 0, false);
}
//------------------------------------------------------------------------------

void Contents::rotate(double angle){
    angle *= pi/180.0;
    cm(cos(angle), sin(angle), -sin(angle), cos(angle), 0, 0);
}
//------------------------------------------------------------------------------

void Contents::preskew(double alpha, double beta){
    alpha *= pi/180.0;
    beta  *= pi/180.0;
    cm(1, tan(alpha), tan(beta), 1, 0, 0, false);
}
//------------------------------------------------------------------------------

void Contents::skew(double alpha, double beta){
    alpha *= pi/180.0;
    beta  *= pi/180.0;
    cm(1, tan(alpha), tan(beta), 1, 0, 0);
}
//------------------------------------------------------------------------------

void Contents::lineWidth(double width){
    int l;
    Number n;
    char* buffer;

    n = width;

    l = n.getLength();
    buffer = new char[l+3];

    n.getOutput(buffer);
    buffer[l++] = ' ';
    buffer[l++] = 'w';
    buffer[l++] = 0;

    addLine(buffer);

    delete[] buffer;
}
//------------------------------------------------------------------------------

void Contents::lineCap(CapStyle style){
    int l;
    Number n;
    char* buffer;

    n = (int)style;

    l = n.getLength();
    buffer = new char[l+3];

    n.getOutput(buffer);
    buffer[l++] = ' ';
    buffer[l++] = 'J';
    buffer[l++] = 0;

    addLine(buffer);

    delete[] buffer;
}
//------------------------------------------------------------------------------

void Contents::lineJoin(JoinStyle style){
    int l;
    Number n;
    char* buffer;

    n = (int)style;

    l = n.getLength();
    buffer = new char[l+3];

    n.getOutput(buffer);
    buffer[l++] = ' ';
    buffer[l++] = 'j';
    buffer[l++] = 0;

    addLine(buffer);

    delete[] buffer;
}
//------------------------------------------------------------------------------

void Contents::lineStyle(double on, double off, double phase){
    int l;
    Number a, b, c;
    char* buffer;

    a = on;
    b = off;
    c = phase;

    l = 1 + a.getLength() + 1 + b.getLength() + 2 + c.getLength();
    buffer = new char[l+3];

    l = 0;
    buffer[l++] = '[';
    l += a.getOutput(buffer+l);
    buffer[l++] = ' ';
    l += b.getOutput(buffer+l);
    buffer[l++] = ']';
    buffer[l++] = ' ';
    l += c.getOutput(buffer+l);

    buffer[l++] = ' ';
    buffer[l++] = 'd';
    buffer[l++] = 0;

    addLine(buffer);

    delete[] buffer;
}
//------------------------------------------------------------------------------

void Contents::lineStyle(double* on, double* off, int count, double phase){
    int        j, l;
    Number* n;
    char*      buffer;

    n = new Number[count*2+1];

    l = 1;
    for(j = 0; j < count; j++){
        n[j*2] = on[j];
        l += n[j*2].getLength();
        l++;
        n[j*2+1] = off[j];
        l += n[j*2+1].getLength();
        l++;
    }
    n[j*2] = phase;
    l++;
    l += n[j*2].getLength();

    buffer = new char[l+3];

    l = 0;
    buffer[l++] = '[';
    for(j = 0; j < count; j++){
        l += n[j*2].getOutput(buffer+l);
        buffer[l++] = ' ';
        l += n[j*2+1].getOutput(buffer+l);
        if(j < count-1) buffer[l++] = ' ';
    }
    buffer[l++] = ']';
    buffer[l++] = ' ';
    l += n[j*2].getOutput(buffer+l);

    buffer[l++] = ' ';
    buffer[l++] = 'd';
    buffer[l++] = 0;

    addLine(buffer);

    delete[] buffer;
    delete[] n;
}
//------------------------------------------------------------------------------

// https://www.101computing.net/cmyk-to-rgb-conversion-algorithm/
void Contents::rgb_to_CMYK(
    double  red , double  green  , double  blue,
    double& cyan, double& magenta, double& yellow, double& black
){
    double          max = red;
    if(max < green) max = green;
    if(max < blue ) max = blue;

    black = 1.0 - max;

    if(black == 1.0){
        cyan    = 0.0;
        magenta = 0.0;
        yellow  = 0.0;
    }else{
        cyan    = (1.0 - red   - black) / (1.0 - black);
        magenta = (1.0 - green - black) / (1.0 - black);
        yellow  = (1.0 - blue  - black) / (1.0 - black);
    }
}
//------------------------------------------------------------------------------

// https://www.101computing.net/cmyk-to-rgb-conversion-algorithm/
void Contents::cmyk_to_RGB(
    double  cyan, double  magenta, double  yellow, double  black,
    double& red , double& green  , double& blue
){
    if(black == 1.0){
        red   = 0.0;
        green = 0.0;
        blue  = 0.0;
    }else{
        red   = (1.0 - cyan   ) * (1.0 - black);
        green = (1.0 - magenta) * (1.0 - black);
        blue  = (1.0 - yellow ) * (1.0 - black);
    }
}
//------------------------------------------------------------------------------

void Contents::strokeColour(double red, double green, double blue){
    if(useCMYK){
        double c, m, y, k;
        rgb_to_CMYK(red, green, blue, c, m, y, k);
        strokeColour(c, m, y, k);
        return;
    }

    int l;
    char* buffer;
    Number r, g, b;

    r = red;
    g = green;
    b = blue;

    l = r.getLength() + 1 + g.getLength() + 1 + b.getLength();
    buffer = new char[l+4];

    l  = r.getOutput(buffer);
    buffer[l++] = ' ';
    l += g.getOutput(buffer+l);
    buffer[l++] = ' ';
    l += b.getOutput(buffer+l);

    buffer[l++] = ' ';
    buffer[l++] = 'R';
    buffer[l++] = 'G';
    buffer[l++] = 0;

    addLine(buffer);

    delete[] buffer;
}
//------------------------------------------------------------------------------

void Contents::strokeColour(double cyan, double magenta, double yellow, double black){
    if(!useCMYK){
        double r, g, b;
        cmyk_to_RGB(cyan, magenta, yellow, black, r, g, b);
        strokeColour(r, g, b);
        return;
    }

    int l;
    char* buffer;
    Number c, m, y, k;

    c = cyan;
    m = magenta;
    y = yellow;
    k = black;

    l = c.getLength() + 1 + m.getLength() + 1 + y.getLength() + 1 + k.getLength();
    buffer = new char[l+3];

    l  = c.getOutput(buffer);
    buffer[l++] = ' ';
    l += m.getOutput(buffer+l);
    buffer[l++] = ' ';
    l += y.getOutput(buffer+l);
    buffer[l++] = ' ';
    l += k.getOutput(buffer+l);

    buffer[l++] = ' ';
    buffer[l++] = 'K';
    buffer[l++] = 0;

    addLine(buffer);

    delete[] buffer;
}
//------------------------------------------------------------------------------

void Contents::fillColour(double red, double green, double blue){
    if(useCMYK){
        double c, m, y, k;
        rgb_to_CMYK(red, green, blue, c, m, y, k);
        fillColour(c, m, y, k);
        return;
    }

    int l;
    char* buffer;
    Number r, g, b;

    r = red;
    g = green;
    b = blue;

    l = r.getLength() + 1 + g.getLength() + 1 + b.getLength();
    buffer = new char[l+4];

    l  = r.getOutput(buffer);
    buffer[l++] = ' ';
    l += g.getOutput(buffer+l);
    buffer[l++] = ' ';
    l += b.getOutput(buffer+l);

    buffer[l++] = ' ';
    buffer[l++] = 'r';
    buffer[l++] = 'g';
    buffer[l++] = 0;

    addLine(buffer);

    delete[] buffer;
}
//------------------------------------------------------------------------------

void Contents::fillColour(double cyan, double magenta, double yellow, double black){
    if(!useCMYK){
        double r, g, b;
        cmyk_to_RGB(cyan, magenta, yellow, black, r, g, b);
        fillColour(r, g, b);
        return;
    }

    int l;
    char* buffer;
    Number c, m, y, k;

    c = cyan;
    m = magenta;
    y = yellow;
    k = black;

    l = c.getLength() + 1 + m.getLength() + 1 + y.getLength() + 1 + k.getLength();
    buffer = new char[l+3];

    l  = c.getOutput(buffer);
    buffer[l++] = ' ';
    l += m.getOutput(buffer+l);
    buffer[l++] = ' ';
    l += y.getOutput(buffer+l);
    buffer[l++] = ' ';
    l += k.getOutput(buffer+l);

    buffer[l++] = ' ';
    buffer[l++] = 'k';
    buffer[l++] = 0;

    addLine(buffer);

    delete[] buffer;
}
//------------------------------------------------------------------------------

// Finds the bezier control points for a best fit to an arc centered at (0, 0)
void findControlPoints(
    double  x1, double  y1, // Start point
    double  a ,             // Angle
    double* x2, double* y2, // Control point 1
    double* x3, double* y3, // Control point 2
    double* x4, double* y4  // End point
){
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
    *x4 = r*cos(a4);
    *y4 = r*sin(a4);

    a5 = a1 + b;
    x5 = r*cos(a5);
    y5 = r*sin(a5);

    b  = cos(b);
    x6 = x5/b;
    y6 = y5/b;

    // Best extimate
    t1 = 6*x6 - 3*x1 - 3*(*x4);
    t2 = 6*y6 - 3*y1 - 3*(*y4);
    if(fabs(t1) > fabs(t2)){
        t = (8*x5 - 4*x1 - 4*(*x4))/t1;
    }else{
        t = (8*y5 - 4*y1 - 4*(*y4))/t2;
    }

    // Newton-Raphson to fit B(1/3) to the circle
    r  = r*r;

    dt = 1e-3;
    t2 = 1.0/3.0; // Fitting B(1/3) to the circle is close enough to the
    t1 = 1.0-t2;  // optimum solution.

    *x2 = (1.0-t)*  x1  + t*x6;
    *y2 = (1.0-t)*  y1  + t*y6;
    *x3 = (1.0-t)*(*x4) + t*x6;
    *y3 = (1.0-t)*(*y4) + t*y6;
     xb = t1*t1*t1*x1 + 3.0*t1*t1*t2*(*x2) + 3.0*t1*t2*t2*(*x3) + t2*t2*t2*(*x4);
     yb = t1*t1*t1*y1 + 3.0*t1*t1*t2*(*y2) + 3.0*t1*t2*t2*(*y3) + t2*t2*t2*(*y4);
     rb = xb*xb + yb*yb;
     e  = rb - r;
    while(e > 1e-12){
        *x2 = (1.0-(t+dt))*  x1  + (t+dt)*x6;
        *y2 = (1.0-(t+dt))*  y1  + (t+dt)*y6;
        *x3 = (1.0-(t+dt))*(*x4) + (t+dt)*x6;
        *y3 = (1.0-(t+dt))*(*y4) + (t+dt)*y6;
         xb = t1*t1*t1*x1 + 3.0*t1*t1*t2*(*x2) + 3.0*t1*t2*t2*(*x3) + t2*t2*t2*(*x4);
         yb = t1*t1*t1*y1 + 3.0*t1*t1*t2*(*y2) + 3.0*t1*t2*t2*(*y3) + t2*t2*t2*(*y4);
         rb = xb*xb + yb*yb;
         de = (rb - r - e)/dt;

         t -= e/de; // Newton-Raphson

        *x2 = (1.0-t)*  x1  + t*x6;
        *y2 = (1.0-t)*  y1  + t*y6;
        *x3 = (1.0-t)*(*x4) + t*x6;
        *y3 = (1.0-t)*(*y4) + t*y6;
         xb = t1*t1*t1*x1 + 3.0*t1*t1*t2*(*x2) + 3.0*t1*t2*t2*(*x3) + t2*t2*t2*(*x4);
         yb = t1*t1*t1*y1 + 3.0*t1*t1*t2*(*y2) + 3.0*t1*t2*t2*(*y3) + t2*t2*t2*(*y4);
         rb = xb*xb + yb*yb;
         e  = rb - r;
    }
}
//------------------------------------------------------------------------------

void Contents::rectangle(double x, double y, double w, double h){
    int l;
    Number a, b, c, d;
    char* buffer;

    a = x;
    b = y;
    c = w;
    d = h;

    l = a.getLength() + 1 +
        b.getLength() + 1 +
        c.getLength() + 1 +
        d.getLength() ;
    buffer = new char[l+4];

    l  = a.getOutput(buffer);
    buffer[l++] = ' ';
    l += b.getOutput(buffer+l);
    buffer[l++] = ' ';
    l += c.getOutput(buffer+l);
    buffer[l++] = ' ';
    l += d.getOutput(buffer+l);

    buffer[l++] = ' ';
    buffer[l++] = 'r';
    buffer[l++] = 'e';
    buffer[l++] = 0;

    addLine(buffer);

    X = x;
    Y = y;

    delete[] buffer;
}
//------------------------------------------------------------------------------

void Contents::circle(double x, double y, double r){
    beginLine(x+r, y     );
    arc      (x  , y, 360);
}
//------------------------------------------------------------------------------

void Contents::ellipse(double x, double y, double rx, double ry){
    double x1, y1; // Bezier Control 1
    double x2, y2; // Bezier Control 2
    double x3, y3; // End

    beginLine(x+rx, y);

    findControlPoints(X-x, Y-y, 90, &x1, &y1, &x2, &y2, &x3, &y3);
    bezier(x+x1, y+y1/rx*ry, x+x2, y+y2/rx*ry, x+x3, y+y3/rx*ry);
    Y = y+y3;

    findControlPoints(X-x, Y-y, 90, &x1, &y1, &x2, &y2, &x3, &y3);
    bezier(x+x1, y+y1/rx*ry, x+x2, y+y2/rx*ry, x+x3, y+y3/rx*ry);

    findControlPoints(X-x, Y-y, 90, &x1, &y1, &x2, &y2, &x3, &y3);
    bezier(x+x1, y+y1/rx*ry, x+x2, y+y2/rx*ry, x+x3, y+y3/rx*ry);
    Y = y+y3;

    findControlPoints(X-x, Y-y, 90, &x1, &y1, &x2, &y2, &x3, &y3);
    bezier(x+x1, y+y1/rx*ry, x+x2, y+y2/rx*ry, x+x3, y+y3/rx*ry);
}
//------------------------------------------------------------------------------

void Contents::beginLine(double x, double y){
    int l;
    Number a, b;
    char* buffer;

    a = x;
    b = y;

    l = a.getLength() + 1 + b.getLength();
    buffer = new char[l+3];

    l  = a.getOutput(buffer);
    buffer[l++] = ' ';
    l += b.getOutput(buffer+l);

    buffer[l++] = ' ';
    buffer[l++] = 'm';
    buffer[l++] = 0;

    addLine(buffer);

    X = x;
    Y = y;

    delete[] buffer;
}
//------------------------------------------------------------------------------

void Contents::line(double x, double y){
    int l;
    Number a, b;
    char* buffer;

    a = x;
    b = y;

    l = a.getLength() + 1 + b.getLength();
    buffer = new char[l+3];

    l  = a.getOutput(buffer);
    buffer[l++] = ' ';
    l += b.getOutput(buffer+l);

    buffer[l++] = ' ';
    buffer[l++] = 'l';
    buffer[l++] = 0;

    addLine(buffer);

    X = x;
    Y = y;

    delete[] buffer;
}
//------------------------------------------------------------------------------

void Contents::arc(double x, double y, double a){
    double x1, y1; // Bezier Control 1
    double x2, y2; // Bezier Control 2
    double x3, y3; // End

    if(fabs(X-x) < 1e-15 && fabs(Y-y) < 1e-15) return;

    if(fabs(a) > 45.001){ // Slightly large so that the circle has 4 segments
        a /= 2.0;
        arc(x, y, a);
        arc(x, y, a);
        return;
    }

    findControlPoints(X-x, Y-y, a, &x1, &y1, &x2, &y2, &x3, &y3);

    bezier(x+x1, y+y1, x+x2, y+y2, x+x3, y+y3);
}
//------------------------------------------------------------------------------

void Contents::arcTo(double x, double y, double a, double ex, double ey){
    double x1, y1; // Bezier Control 1
    double x2, y2; // Bezier Control 2
    double x3, y3; // End

    if(fabs(X-x) < 1e-15 && fabs(Y-y) < 1e-15) return;

    if(fabs(a) > 45.001){ // Slightly large so that the circle has 4 segments
        a /= 2.0;
        arc  (x, y, a);
        arcTo(x, y, a, ex, ey);
        return;
    }

    findControlPoints(X-x, Y-y, a, &x1, &y1, &x2, &y2, &x3, &y3);

    static bool once = false;
    if(!once){
        if(fabs(ex - (x+x3)) > 100e-9 || fabs(ey - (y+y3)) > 100e-9)
            printf("Output warning: Calculated and forced arc endpoints do not align\n");
        once = true;
    }

    bezier(x+x1, y+y1, x+x2, y+y2, ex, ey);
}
//------------------------------------------------------------------------------

void Contents::bezier(
    double c1x, double c1y,
    double c2x, double c2y,
    double   x, double   y
){
    int l;
    Number a, b, c, d, e, f;
    char* buffer;

    a = c1x;
    b = c1y;
    c = c2x;
    d = c2y;
    e =   x;
    f =   y;

    l = a.getLength() + 1 +
        b.getLength() + 1 +
        c.getLength() + 1 +
        d.getLength() + 1 +
        e.getLength() + 1 +
        f.getLength() ;
    buffer = new char[l+3];

    l  = a.getOutput(buffer);
    buffer[l++] = ' ';
    l += b.getOutput(buffer+l);
    buffer[l++] = ' ';
    l += c.getOutput(buffer+l);
    buffer[l++] = ' ';
    l += d.getOutput(buffer+l);
    buffer[l++] = ' ';
    l += e.getOutput(buffer+l);
    buffer[l++] = ' ';
    l += f.getOutput(buffer+l);

    buffer[l++] = ' ';
    buffer[l++] = 'c';
    buffer[l++] = 0;

    addLine(buffer);

    X = x;
    Y = y;

    delete[] buffer;
}
//------------------------------------------------------------------------------

void Contents::close(){
    addLine("h");
}
//------------------------------------------------------------------------------

void Contents::stroke(){
    addLine("S");
}
//------------------------------------------------------------------------------

void Contents::fill(){
    addLine("f");
}
//------------------------------------------------------------------------------

void Contents::fillEvenOdd(){
    addLine("f*");
}
//------------------------------------------------------------------------------

void Contents::fillStroke(){
    addLine("B");
}
//------------------------------------------------------------------------------

void Contents::clip(){
    addLine("W* n");
}
//------------------------------------------------------------------------------

void Contents::beginText(){
    addLine("BT");
}
//------------------------------------------------------------------------------

void Contents::font(Font* font, double size){
    int   l;
    char* buffer;

    Number number;

    currentFont = font;
    fontSize    = size;

    number = size;

    l = font->name.getLength() + 1 + number.getLength();
    buffer = new char[l+4];

    l  = font->name.getOutput(buffer);
    buffer[l++] = ' ';
    l += number.getOutput(buffer+l);

    buffer[l++] = ' ';
    buffer[l++] = 'T';
    buffer[l++] = 'f';
    buffer[l++] = 0;

    addLine(buffer);

    delete[] buffer;
}
//------------------------------------------------------------------------------

void Contents::raise(double raise){
    int   l;
    char* buffer;

    Number number;

    number = raise;

    l = number.getLength();
    buffer = new char[l+4];

    l = number.getOutput(buffer);

    buffer[l++] = ' ';
    buffer[l++] = 'T';
    buffer[l++] = 's';
    buffer[l++] = 0;

    addLine(buffer);

    delete[] buffer;
}
//------------------------------------------------------------------------------

void Contents::textPos_mm(double x, double y){
    textPos(x/25.4*72, y/25.4*72);
}
//------------------------------------------------------------------------------

void Contents::textPos(double x, double y){
    int   l;
    char* buffer;

    Number a, b;

    a = x;
    b = y;

    l = a.getLength() + 1 + b.getLength();
    buffer = new char[l+4];

    l  = a.getOutput(buffer);
    buffer[l++] = ' ';
    l += b.getOutput(buffer+l);

    buffer[l++] = ' ';
    buffer[l++] = 'T';
    buffer[l++] = 'd';
    buffer[l++] = 0;

    addLine(buffer);

    delete[] buffer;
}
//------------------------------------------------------------------------------

void Contents::lineSpacing(double spacing){
    int   l;
    char* buffer;

    Number number;

    number = spacing;

    l = number.getLength();
    buffer = new char[l+4];

    l = number.getOutput(buffer);

    buffer[l++] = ' ';
    buffer[l++] = 'T';
    buffer[l++] = 'L';
    buffer[l++] = 0;

    addLine(buffer);

    delete[] buffer;
}
//------------------------------------------------------------------------------

void Contents::text(const char* text){
    int j;
    for(j = 0; text[j]; j++);
    Contents::text(text, j);
}
//------------------------------------------------------------------------------

void Contents::text(const char* text, int length){
    int    j, q, l;
    bool   kerning = false;
    char*  buffer;
    double offset;

    String string;
    Number number;

    for(j = 1; j < length; j++){
        if(currentFont->metrics.kerning(text[j-1], text[j]) != 0.0){
            kerning = true;
            break;
        }
    }

    string.set(text, length);

    l = string.getLength();
    buffer = new char[l*10];

    if(kerning){
        l = 0;
        buffer[l++] = '[';
        j = 0;
        for(q = 1; q < length; q++){
            offset = currentFont->metrics.kerning(text[q-1], text[q]);
            if(offset != 0.0){
                string.set(text+j, q-j);
                number = -offset;
                l += string.getOutput(buffer + l);
                l += number.getOutput(buffer + l);
                j = q;
            }
        }
        string.set(text+j, q-j);
        l += string.getOutput(buffer + l);
        buffer[l++] = ']';
        buffer[l++] = ' ';
        buffer[l++] = 'T';
        buffer[l++] = 'J';
        buffer[l++] = 0;

    }else{ // No kerning
        l = string.getOutput(buffer);
        buffer[l++] = ' ';
        buffer[l++] = 'T';
        buffer[l++] = 'j';
        buffer[l++] = 0;
    }

    addLine(buffer);

    delete[] buffer;
}
//------------------------------------------------------------------------------

void Contents::subscript(const char* text){
    if(!currentFont) return;

    int prevSize = fontSize;

    font(currentFont, fontSize*0.7);
    raise(-1.5/7.0*fontSize);
    Contents::text(text);
    raise(0);

    font(currentFont, prevSize);
}
//------------------------------------------------------------------------------

void Contents::superscript(const char* text){
    if(!currentFont) return;

    int prevSize = fontSize;

    font(currentFont, fontSize*0.7);
    raise(0.52*fontSize);
    Contents::text(text);
    raise(0);

    font(currentFont, prevSize);
}
//------------------------------------------------------------------------------

void Contents::newLine(){
    addLine("T*");
}
//------------------------------------------------------------------------------

void Contents::endText(){
    addLine("ET");
}
//------------------------------------------------------------------------------

void Contents::form(Form* form){
    int l;
    char* buffer;

    l = form->name.getLength();
    buffer = new char[l+4];

    form->name.getOutput(buffer);
    buffer[l++] = ' ';
    buffer[l++] = 'D';
    buffer[l++] = 'o';
    buffer[l++] = 0;

    addLine(buffer);

    delete[] buffer;
}
//------------------------------------------------------------------------------

void Contents::image(Image* image, double scale){
    int l;
    char* buffer;

    push();
        Contents::scale(image->width_mm*scale, image->height_mm*scale);

        l = image->name.getLength();
        buffer = new char[l+4];

        image->name.getOutput(buffer);
        buffer[l++] = ' ';
        buffer[l++] = 'D';
        buffer[l++] = 'o';
        buffer[l++] = 0;

        addLine(buffer);
    pop();

    delete[] buffer;
}
//------------------------------------------------------------------------------
