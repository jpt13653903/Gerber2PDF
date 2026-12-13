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

#include "gerber/Macro.h"
using namespace gerber;
//------------------------------------------------------------------------------

#include <math.h>
#include <stdio.h>
#include "gerber/Render.h"
//------------------------------------------------------------------------------

#define pi 3.141592653589793238463
//------------------------------------------------------------------------------

Macro::Macro(){
    name            = 0;
    primitives      = 0;
    primitives_last = 0;
    render_list     = 0;
    render_last     = 0;
    modifiers       = 0;
    inches          = true;
    exposure        = true;
    new_modifiers   = false;
}
//------------------------------------------------------------------------------

Macro::~Macro(){
    if(name        ) delete    name;
    if(primitives  ) delete    primitives;
    if(new_modifiers) delete[] modifiers;
}
//------------------------------------------------------------------------------

Macro::OperatorItem::OperatorItem(){
    operation = Operator::Literal;
    left      = 0;
    right     = 0;
    index     = 0;
    value     = 0;
}
//------------------------------------------------------------------------------

Macro::OperatorItem::~OperatorItem(){
    if(left ) delete left;
    if(right) delete right;
}
//------------------------------------------------------------------------------

Macro::PrimitiveItem::PrimitiveItem(){
    primitive      = Primitive::EndOfFile;
    modifier       = 0;
    modifier_count = 0;
    index          = 0;
    next           = 0;
}
//------------------------------------------------------------------------------

Macro::PrimitiveItem::~PrimitiveItem(){
    int j;
    for(j = 0; j < modifier_count; j++){
        if(modifier[j]) delete modifier[j];
    }

    if(next) delete next; // Hopefully this is a short list :-)
}
//------------------------------------------------------------------------------

void Macro::add(Render* render){
    if(render_list){
        render_last->next = render;
    }else{
        render_list = render;
    }
    render_last = render;
}
//------------------------------------------------------------------------------

double Macro::evaluate(OperatorItem* root){
    double left, right;

    if(!root) return 0.0;

    switch(root->operation){
        case Operator::Add:
            left  = evaluate(root->left);
            right = evaluate(root->right);
            return left + right;

        case Operator::Subtract:
            left  = evaluate(root->left);
            right = evaluate(root->right);
            return left - right;

        case Operator::Multiply:
            left  = evaluate(root->left);
            right = evaluate(root->right);
            return left * right;

        case Operator::Divide:
            left  = evaluate(root->left);
            right = evaluate(root->right);
            return left / right;

        case Operator::Variable:
            if(root->index > 0 && root->index <= modifier_count){
                return modifiers[root->index-1];
            }else{
                return 0.0;
            }

        case Operator::Literal:
            return root->value;

        default:
            return 0.0;
    }
}
//------------------------------------------------------------------------------

double Macro::get_mm(double number){
    if(inches) number *= 25.4;
    return number;
}
//------------------------------------------------------------------------------

void Macro::render_line(
    double x1, double y1,
    double x2, double y2,
    double x3, double y3,
    double x4, double y4,
    double x_r, double y_r,
    double A
){
    double r, a;

    Render* render;

    // Translate to center
    x1 -= x_r;
    y1 -= y_r;
    x2 -= x_r;
    y2 -= y_r;
    x3 -= x_r;
    y3 -= y_r;
    x4 -= x_r;
    y4 -= y_r;

    // Rotate the corners
    r  = sqrt (y1*y1 + x1*x1);
    a  = atan2(y1    , x1   ) + A;
    x1 = x_r + r*cos(a);
    y1 = y_r + r*sin(a);

    r  = sqrt (y2*y2 + x2*x2);
    a  = atan2(y2    , x2   ) + A;
    x2 = x_r + r*cos(a);
    y2 = y_r + r*sin(a);

    r  = sqrt (y3*y3 + x3*x3);
    a  = atan2(y3    , x3   ) + A;
    x3 = x_r + r*cos(a);
    y3 = y_r + r*sin(a);

    r  = sqrt (y4*y4 + x4*x4);
    a  = atan2(y4    , x4   ) + A;
    x4 = x_r + r*cos(a);
    y4 = y_r + r*sin(a);

    // Draw the line
    render = new Render;
    render->command = Command::BeginLine;
    render->X       = get_mm(x1);
    render->Y       = get_mm(y1);
    add(render);

    render = new Render;
    render->command = Command::Line;
    render->X       = get_mm(x2);
    render->Y       = get_mm(y2);
    add(render);

    render = new Render;
    render->command = Command::Line;
    render->X       = get_mm(x3);
    render->Y       = get_mm(y3);
    add(render);

    render = new Render;
    render->command = Command::Line;
    render->X       = get_mm(x4);
    render->Y       = get_mm(y4);
    add(render);

    render = new Render;
    render->command = Command::Close;
    add(render);
}
//------------------------------------------------------------------------------

bool Macro::render_circle(PrimitiveItem* primitive){
    int j;
    Render* render;

    const int modifier_count = 5;

    double modifier[modifier_count];

    for(j = 0; j < modifier_count; j++){
        if(j < primitive->modifier_count){
            modifier[j] = evaluate(primitive->modifier[j]);
        }else{
            modifier[j] = 0.0;
        }
    }

    if      (modifier[0] == 0.0){
        exposure = false;
    }else if(modifier[0] == 1.0){
        exposure = true;
    }else{
        exposure = !exposure;
    }

    double d = modifier[1];
    double x = modifier[2];
    double y = modifier[3];
    double a = modifier[4] * pi/180.0;
    double s = sin(a);
    double c = cos(a);

    render = new Render;
    render->command = Command::Circle; // Circles are rendered CCW
    render->X       = get_mm(c*x - s*y);
    render->Y       = get_mm(s*x + c*y);
    render->W       = get_mm(d);
    add(render);

    render = new Render;
    if(exposure) render->command = Command::Fill;
    else         render->command = Command::Erase;
    add(render);

    return true;
}
//------------------------------------------------------------------------------

bool Macro::render_line_vector(PrimitiveItem* primitive){
    int j;
    Render* render;

    const int modifier_count = 7;

    double modifier[modifier_count];

    for(j = 0; j < modifier_count; j++){
        if(j < primitive->modifier_count){
            modifier[j] = evaluate(primitive->modifier[j]);
        }else{
            modifier[j] = 0.0;
        }
    }

    if      (modifier[0] == 0.0){
        exposure = false;
    }else if(modifier[0] == 1.0){
        exposure = true;
    }else{
        exposure = !exposure;
    }

    double w , a ; // Width; Angle
    double a1, a2; // Angles of Start and End
    double r1, r2; // Radii of Start and End
    double x1, y1; // Start
    double x2, y2; // End
    double x3, y3; // Unit vector perpendicular to the line
    double x4, y4; // Corner1
    double x5, y5; // Corner2
    double x6, y6; // Corner3
    double x7, y7; // Corner4

    // Give the modifiers some names
    w  = modifier[1];
    a  = modifier[6] * pi/180.0;
    x1 = modifier[2];
    y1 = modifier[3];
    x2 = modifier[4];
    y2 = modifier[5];

    // Calculate the actual start and end points
    r1 = sqrt (y1*y1 + x1*x1);
    a1 = atan2(y1,     x1) + a;
    x1 = r1*cos(a1);
    y1 = r1*sin(a1);

    r2 = sqrt (y2*y2 + x2*x2);
    a2 = atan2(y2,     x2) + a;
    x2 = r2*cos(a2);
    y2 = r2*sin(a2);

    // Calculate the unit-vector perpendicular to the line
    a  = atan2(y2-y1, x2-x1);
    a += pi/2.0;
    x3 = cos(a);
    y3 = sin(a);

    // Scale the unit vector with the line width
    w  /= 2.0;
    x3 *= w;
    y3 *= w;

    // Calculate the corners
    x4  = x1 - x3;
    y4  = y1 - y3;
    x5  = x2 - x3;
    y5  = y2 - y3;
    x6  = x2 + x3;
    y6  = y2 + y3;
    x7  = x1 + x3;
    y7  = y1 + y3;

    // Draw the line
    render = new Render;
    render->command = Command::BeginLine;
    render->X       = get_mm(x4);
    render->Y       = get_mm(y4);
    add(render);

    render = new Render;
    render->command = Command::Line;
    render->X       = get_mm(x5);
    render->Y       = get_mm(y5);
    add(render);

    render = new Render;
    render->command = Command::Line;
    render->X       = get_mm(x6);
    render->Y       = get_mm(y6);
    add(render);

    render = new Render;
    render->command = Command::Line;
    render->X       = get_mm(x7);
    render->Y       = get_mm(y7);
    add(render);

    render = new Render;
    render->command = Command::Close;
    add(render);

    render = new Render;
    if(exposure) render->command = Command::Fill;
    else         render->command = Command::Erase;
    add(render);

    return true;
}
//------------------------------------------------------------------------------

bool Macro::render_line_center(PrimitiveItem* primitive){
    int j;

    const int modifier_count = 6;

    double modifier[modifier_count];

    for(j = 0; j < modifier_count; j++){
        if(j < primitive->modifier_count){
            modifier[j] = evaluate(primitive->modifier[j]);
        }else{
            modifier[j] = 0.0;
        }
    }

    if      (modifier[0] == 0.0){
        exposure = false;
    }else if(modifier[0] == 1.0){
        exposure = true;
    }else{
        exposure = !exposure;
    }

    double a     ; // Rotation
    double w , h ; // Width and Height
    double x0, y0; // Center
    double x1, y1; // Corner 1
    double x2, y2; // Corner 2
    double x3, y3; // Corner 3
    double x4, y4; // Corner 4

    // Give the modifiers some names
    w  = modifier[1];
    h  = modifier[2];
    x0 = modifier[3];
    y0 = modifier[4];
    a  = modifier[5] * pi/180.0;

    // Calculate the corners without rotation
    w /= 2.0;
    h /= 2.0;

    x1 = x0 - w;
    y1 = y0 - h;
    x2 = x0 + w;
    y2 = y0 - h;
    x3 = x0 + w;
    y3 = y0 + h;
    x4 = x0 - w;
    y4 = y0 + h;

    render_line(x1, y1, x2, y2, x3, y3, x4, y4, 0, 0, a);

    Render* render = new Render;
    if(exposure) render->command = Command::Fill;
    else         render->command = Command::Erase;
    add(render);

    return true;
}
//------------------------------------------------------------------------------

bool Macro::render_line_lower_left(PrimitiveItem* primitive){
    int j;

    const int modifier_count = 6;

    double modifier[modifier_count];

    for(j = 0; j < modifier_count; j++){
        if(j < primitive->modifier_count){
            modifier[j] = evaluate(primitive->modifier[j]);
        }else{
            modifier[j] = 0.0;
        }
    }

    if      (modifier[0] == 0.0){
        exposure = false;
    }else if(modifier[0] == 1.0){
        exposure = true;
    }else{
        exposure = !exposure;
    }

    double a     ; // Rotation
    double w , h ; // Lower Left
    double x1, y1; // Corner 1
    double x2, y2; // Corner 2
    double x3, y3; // Corner 3
    double x4, y4; // Corner 4

    // Give the modifiers some names
    w  = modifier[1];
    h  = modifier[2];
    x1 = modifier[3];
    y1 = modifier[4];
    a  = modifier[5] * pi/180.0;

    // Calculate the corners without rotation
    x2 = x1 + w;
    y2 = y1;
    x3 = x1 + w;
    y3 = y1 + h;
    x4 = x1;
    y4 = y1 + h;

    render_line(x1, y1, x2, y2, x3, y3, x4, y4, 0, 0, a);

    Render* render = new Render;
    if(exposure) render->command = Command::Fill;
    else         render->command = Command::Erase;
    add(render);

    return true;
}
//------------------------------------------------------------------------------

bool Macro::render_outline(PrimitiveItem* primitive){
    int j;
    Render* render;

    int modifier_count = primitive->modifier_count;

    double* modifier = new double[modifier_count];

    for(j = 0; j < modifier_count; j++){
        modifier[j] = evaluate(primitive->modifier[j]);
    }

    if      (modifier[0] == 0.0){
        exposure = false;
    }else if(modifier[0] == 1.0){
        exposure = true;
    }else{
        exposure = !exposure;
    }

    int     N = (modifier_count - 5.0) / 2.0 + 1.0; // Total number of points
    double  A; // Rotation;

    double  r, a; // Temporary
    double* x = new double[N]; // Points on polygon
    double* y = new double[N];

    for(j = 0; j < N; j++){
        x[j] = modifier[2*j+2];
        y[j] = modifier[2*j+3];
    }
    A = modifier[2*j+2] * pi/180.0;

    // Make sure the polygon is closed
    x[N-1] = x[0];
    y[N-1] = y[0];

    // Rotate the points
    for(j = 0; j < N; j++){
        r    = sqrt (y[j]*y[j] + x[j]*x[j]);
        a    = atan2(y[j]      , x[j]) + A;
        x[j] = r*cos(a);
        y[j] = r*sin(a);
    }

    // Determine the wind
    bool   ccw;
    double area = 0.0; // Actually double the area
    for(j = 0; j < N-1; j++){
        area += (x[j]-x[j+1])*(y[j]+y[j+1]);
    }

    if(area > 0.0){
        ccw = true;
    }else{
        ccw = false;
    }

    if(ccw){
        render = new Render;
        render->command = Command::BeginLine;
        render->X       = get_mm(x[0]);
        render->Y       = get_mm(y[0]);
        add(render);

        for(j = 1; j < N-1; j++){
            render = new Render;
            render->command = Command::Line;
            render->X       = get_mm(x[j]);
            render->Y       = get_mm(y[j]);
            add(render);
        }

    }else{
        render = new Render;
        render->command = Command::BeginLine;
        render->X       = get_mm(x[N-1]);
        render->Y       = get_mm(y[N-1]);
        add(render);

        for(j = N-2; j > 0; j--){
            render = new Render;
            render->command = Command::Line;
            render->X       = get_mm(x[j]);
            render->Y       = get_mm(y[j]);
            add(render);
        }
    }

    render = new Render;
    render->command = Command::Close;
    add(render);

    render = new Render;
    if(exposure) render->command = Command::Fill;
    else         render->command = Command::Erase;
    add(render);

    delete[] x;
    delete[] y;
    delete[] modifier;

    return true;
}
//------------------------------------------------------------------------------

bool Macro::render_polygon(PrimitiveItem* primitive){
    int j;
    Render* render;

    const int modifier_count = 6;

    double modifier[modifier_count];

    for(j = 0; j < modifier_count; j++){
        if(j < primitive->modifier_count){
            modifier[j] = evaluate(primitive->modifier[j]);
        }else{
            modifier[j] = 0.0;
        }
    }

    if      (modifier[0] == 0.0){
        exposure = false;
    }else if(modifier[0] == 1.0){
        exposure = true;
    }else{
        exposure = !exposure;
    }

    int     N;
    double  X, Y, R, A;

    N = modifier[1];
    X = modifier[2];
    Y = modifier[3];
    R = modifier[4]/2.0;
    A = modifier[5]*pi/180.0;

    double  r, a, da;
    double* x = new double[N];
    double* y = new double[N];

    da = 2.0*pi / N;

    r = sqrt (Y*Y + X*X);
    a = atan2(Y   , X  ) + A;
    X = r*cos(a);
    Y = r*sin(a);

    a = A;
    for(j = 0; j < N; j++){
        x[j] = X + R*cos(a);
        y[j] = Y + R*sin(a);
        a   += da;
    }

    render = new Render;
    render->command = Command::BeginLine;
    render->X       = get_mm(x[0]);
    render->Y       = get_mm(y[0]);
    add(render);

    for(j = 1; j < N; j++){
        render = new Render;
        render->command = Command::Line;
        render->X       = get_mm(x[j]);
        render->Y       = get_mm(y[j]);
        add(render);
    }

    render = new Render;
    render->command = Command::Close;
    add(render);

    render = new Render;
    if(exposure) render->command = Command::Fill;
    else         render->command = Command::Erase;
    add(render);

    delete[] x;
    delete[] y;

    return true;
}
//------------------------------------------------------------------------------

bool Macro::render_moire(PrimitiveItem* primitive){
    int j;
    Render* render;

    const int modifier_count = 9;

    double modifier[modifier_count];

    for(j = 0; j < modifier_count; j++){
        if(j < primitive->modifier_count){
            modifier[j] = evaluate(primitive->modifier[j]);
        }else{
            modifier[j] = 0.0;
        }
    }

    // Rings:
    double X, Y;      // Center
    double od;        // Outer Diameter
    double thickness; // Thickness
    double gap;       // Gap
    int    N;         // Number

    // Cross hair:
    double width;     // Thickness
    double length;    // Length
    double rotation;  // Rotation

    X         = modifier[0];
    Y         = modifier[1];
    od        = modifier[2];
    thickness = modifier[3];
    gap       = modifier[4];
    N         = modifier[5];

    width    = modifier[6];
    length   = modifier[7];
    rotation = modifier[8];

    // Draw rings:
    double d = od;
    for(j = 0; j < N; j++){
        if(d < width) break;
        render = new Render;
        render->command = Command::Circle;
        render->X       = get_mm(X);
        render->Y       = get_mm(Y);
        render->W       = get_mm(d);
        add(render);

        d -= thickness*2.0;
        if(d < width) break;
        render = new Render;
        render->command = Command::BeginLine;
        render->X       = get_mm(X + d/2.0);
        render->Y       = get_mm(Y);
        add(render);
        render = new Render;
        render->command = Command::Arc;
        render->X       = get_mm(X);
        render->Y       = get_mm(Y);
        render->A       = -360.0;
        add(render);

        d -= gap*2.0;
    }

    // Draw the cross hairs
    double dx, dy;
    double x1, y1;
    double x2, y2;
    double x3, y3;
    double x4, y4;

    dx = width /2.0;
    dy = length/2.0;

    x1 = -dx;
    y1 = -dy;
    x2 = +dx;
    y2 = -dy;
    x3 = +dx;
    y3 = +dy;
    x4 = -dx;
    y4 = +dy;

    render_line(
        X+x1, Y+y1,
        X+x2, Y+y2,
        X+x3, Y+y3,
        X+x4, Y+y4,
        X   , Y   ,
        rotation
    );
    render_line(
        X+x1, Y+y1,
        X+x2, Y+y2,
        X+x3, Y+y3,
        X+x4, Y+y4,
        X   , Y   ,
        rotation+pi/2.0
    );

    render = new Render;
    render->command = Command::Fill;
    add(render);

    return true;
}
//------------------------------------------------------------------------------

bool Macro::render_thermal(PrimitiveItem* primitive){
    int j;
    Render* render;

    const int modifier_count = 6;

    double modifier[modifier_count];

    for(j = 0; j < modifier_count; j++){
        if(j < primitive->modifier_count){
            modifier[j] = evaluate(primitive->modifier[j]);
        }else{
            modifier[j] = 0.0;
        }
    }

    double X, Y;
    double od;
    double id;
    double gap;
    double rot;

    X   = modifier[0];
    Y   = modifier[1];
    od  = modifier[2];
    id  = modifier[3];
    gap = modifier[4];
    rot = modifier[5];

    double x1, y1;
    double x2, y2;
    double a1, a2; // Inner and outer angles
    double r , t ;

    od  /= 2.0;
    id  /= 2.0;
    gap /= 2.0;
    rot *= pi/180.0;

    x1 = sqrt(od*od - gap*gap);
    y1 = gap;
    x2 = gap;
    y2 = sqrt(id*id - gap*gap);

    a1 = -2.0*atan2(y1, x1) + pi/2.0;
    a2 =  2.0*atan2(y2, x2) - pi/2.0;

    r  = sqrt (y1*y1 + x1*x1);
    t  = atan2(y1    , x1   ) + rot;
    x1 = r*cos(t);
    y1 = r*sin(t);

    r  = sqrt (y2*y2 + x2*x2);
    t  = atan2(y2    , x2   ) + rot;
    x2 = r*cos(t);
    y2 = r*sin(t);

    a1 *= 180.0/pi;
    a2 *= 180.0/pi;

    for(j = 0; j < 4; j++){
        render = new Render;
        render->command = Command::BeginLine;
        render->X       = get_mm(X+x1);
        render->Y       = get_mm(Y+y1);
        add(render);

        render = new Render;
        render->command = Command::Arc;
        render->X       = get_mm(X);
        render->Y       = get_mm(Y);
        render->A       = a1;
        add(render);

        render = new Render;
        render->command = Command::Line;
        render->X       = get_mm(X+x2);
        render->Y       = get_mm(Y+y2);
        add(render);

        render = new Render;
        render->command = Command::Arc;
        render->X       = get_mm(X);
        render->Y       = get_mm(Y);
        render->A       = -a2;
        add(render);

        render = new Render;
        render->command = Command::Close;
        add(render);

        // Rotate 90 deg
        t  =  x1;
        x1 = -y1;
        y1 =   t;
        t  =  x2;
        x2 = -y2;
        y2 =   t;
    }

    render = new Render;
    render->command = Command::Fill;
    add(render);

    return true;
}
//------------------------------------------------------------------------------

bool Macro::render_assignment(PrimitiveItem* primitive){
    int     j, t;
    double* temp;

    if(primitive->modifier_count < 1) return false;

    if(primitive->index > modifier_count){
        t              = modifier_count;
        modifier_count = primitive->index;

        temp = new double[modifier_count];
        for(j = 0; j < t; j++){
            temp[j] = modifiers[j];
        }
        for(; j < modifier_count; j++){
            temp[j] = 0.0;
        }

        if(new_modifiers) delete[] modifiers;
        modifiers     = temp;
        new_modifiers = true;
    }

    modifiers[primitive->index-1] = evaluate(primitive->modifier[0]);

    return true;
}
//------------------------------------------------------------------------------

Render* Macro::render(double* modifiers, int modifier_count){
    render_list = 0;
    render_last = 0;

    if(new_modifiers) delete[] Macro::modifiers;
    new_modifiers = false;

    exposure     = true;

    Macro::modifiers      = modifiers;
    Macro::modifier_count = modifier_count;

    PrimitiveItem* primitive = primitives;
    while(primitive){
        switch(primitive->primitive){
            case Primitive::Circle:
                if(!render_circle(primitive)) return 0;
                break;

            case Primitive::LineVector:
            case Primitive::LineVector2:
                if(!render_line_vector(primitive)) return 0;
                break;

            case Primitive::LineCenter:
                if(!render_line_center(primitive)) return 0;
                break;

            case Primitive::LineLowerLeft:
                if(!render_line_lower_left(primitive)) return 0;
                break;

            case Primitive::Outline:
                if(!render_outline(primitive)) return 0;
                break;

            case Primitive::Polygon:
                if(!render_polygon(primitive)) return 0;
                break;

            case Primitive::Moire:
                if(!render_moire(primitive)) return 0;
                break;

            case Primitive::Thermal:
                if(!render_thermal(primitive)) return 0;
                break;

            case Primitive::Assignment:
                if(!render_assignment(primitive)) return 0;
                break;

            default:
                break;
        }
        primitive = primitive->next;
    }

    return render_list;
}
//------------------------------------------------------------------------------

void Macro::add(PrimitiveItem* primitive){
    if(!primitive) return;

    if(primitives){
        primitives_last->next = primitive;
    }else{
        primitives = primitive;
    }

    primitives_last = primitive;
}
//------------------------------------------------------------------------------

bool Macro::get_float(double* number){
    int       integer = 0;
    bool      sign    = false;
    double    scale   = 0.1;
    unsigned  i       = index;

    // This could be an optional argument
    if(index < length && buffer[index] == '*'){
        return true;
    }

    if(index < length && buffer[index] == '-'){
        sign = true;
        index++;
    }else if(index < length && buffer[index] == '+'){
        index++;
    }

    while(index < length){
        if(buffer[index] >= '0' && buffer[index] <= '9'){
            integer *= 10;
            integer += buffer[index] - '0';
            index++;
        }else{
            break;
        }
    }

    *number = integer;

    if(index < length && buffer[index] == '.'){
        index++;
        while(index < length){
            if(buffer[index] >= '0' && buffer[index] <= '9'){
                *number += (buffer[index] - '0') * scale;
                scale *= 0.1;
                index++;
            }else{
                break;
            }
        }
    }

    if(index < length){
        if(sign) *number *= -1.0;
        return (index > i);
    }

    index = i;
    return false;
}
//------------------------------------------------------------------------------

bool Macro::integer(int* integer){
    bool     sign = false;
    unsigned i    = index;

    *integer = 0;

    if(index < length && buffer[index] == '-'){
        sign = true;
        index++;
    }else if(index < length && buffer[index] == '+'){
        index++;
    }

    while(index < length){
        if(buffer[index] >= '0' && buffer[index] <= '9'){
            *integer *= 10;
            *integer += buffer[index] - '0';
            index++;
        }else{
            if(sign) *integer *= -1;
            return (index > i);
        }
    }

    index = i;
    return false;
}
//------------------------------------------------------------------------------

void Macro::white_space(){
    while(index < length){
        switch(buffer[index]){
            case ' ' :
            case '\t':
            case '\r':
            case '\n':
                break;

            default:
                return;
        }
        index++;
    }
}
//------------------------------------------------------------------------------

// Term {("+" | "-") Term};
Macro::OperatorItem* Macro::modifier(){
    Operator      operation;
    OperatorItem* left;
    OperatorItem* root;

    white_space();

    left = term();
    if(!left) return 0;

    while(index < length){
        switch(buffer[index]){
            case '+':
                operation = Operator::Add;
                break;

            case '-':
                operation = Operator::Subtract;
                break;

            default:
                return left;
        }
        index++;

        root = new OperatorItem;
        root->operation = operation;
        root->left      = left;
        root->right     = term();

        left = root;
    }

    delete left;

    return 0;
}
//------------------------------------------------------------------------------

// Factor {("x" | "X" | "/") Factor};
Macro::OperatorItem* Macro::term(){
    Operator      operation;
    OperatorItem* left;
    OperatorItem* root;

    white_space();

    left = factor();
    if(!left) return 0;

    while(index < length){
        switch(buffer[index]){
            case 'x':
            case 'X':
                operation = Operator::Multiply;
                break;

            case '/':
                operation = Operator::Divide;
                break;

            default:
                return left;
        }
        index++;

        root = new OperatorItem;
        root->operation = operation;
        root->left      = left;
        root->right     = factor();

        left = root;
    }

    delete left;

    return 0;
}
//------------------------------------------------------------------------------

// ["+" | "-"] (("(" Modifier ")") | Variable | Float)
Macro::OperatorItem* Macro::factor(){
    bool          negative = false;
    double        d;
    OperatorItem* item;

    white_space();

    if(index >= length) return 0;
    if(buffer[index] == '-'){
        negative = true;
        index++; white_space();

    }else if(buffer[index] == '+'){
        index++; white_space();
    }

    if(buffer[index] == '('){
        index++;

        item = modifier();
        if(!item){
            printf("Error: Expression expected\n");
            return 0;
        }

        white_space();

        if(buffer[index] != ')'){
            printf("Error: ')' expected\n");
            delete item;
            return 0;
        }
        index++;

    }else{
        item = variable();
        if(!item){
            d = 0.0; // Default in case the argument is optional
            if(!get_float(&d)){
                printf("Error: Float expected\n");
                return 0;
            }
            item = new OperatorItem;
            item->operation = Operator::Literal;
            item->value     = d;
        }
    }

    if(item && negative){
        OperatorItem* root    = new OperatorItem;
        root->operation       = Operator::Multiply;
        root->left            = new OperatorItem;
        root->left->operation = Operator::Literal;
        root->left->value     = -1;
        root->right           = item;
        item = root;
    }

    return item;
}
//------------------------------------------------------------------------------

// "$" Integer
Macro::OperatorItem* Macro::variable(){
    int           i;
    OperatorItem* item;

    white_space();

    if(index >= length)      return 0;
    if(buffer[index] != '$') return 0;
    index++;

    if(!integer(&i)){
        index--;
        return 0;
    }

    item = new OperatorItem;
    item->operation = Operator::Variable;
    item->index     = i;

    return item;
}
//------------------------------------------------------------------------------

bool Macro::comment(){
    while(index < length){
        if(buffer[index] == '*') return true;
        index++;
    }

    return false;
}
//------------------------------------------------------------------------------

bool Macro::circle(){
    PrimitiveItem* item;

    int  j;
    bool b = true;

    white_space();

    const int modifier_count = 5;

    item = new PrimitiveItem;
    item->primitive      = Primitive::Circle;
    item->modifier_count = modifier_count;
    item->modifier       = new OperatorItem*[modifier_count];

    for(j = 0; j < modifier_count; j++){
        item->modifier[j] = 0;
    }

    white_space();

    j = 0;
    while(b && index < length && j < modifier_count){
        if(buffer[index] == ','){
            index++;
            b = (item->modifier[j++] = modifier());
        }else{
            break; // It is legal to specify fewer modifiers than the maximum
        }
        white_space();
    }

    add(item);

    return b;
}
//------------------------------------------------------------------------------

bool Macro::line_vector(){
    PrimitiveItem* item;

    int  j;
    bool b = true;

    white_space();

    const int modifier_count = 7;

    item = new PrimitiveItem;
    item->primitive      = Primitive::LineVector;
    item->modifier_count = modifier_count;
    item->modifier       = new OperatorItem*[modifier_count];

    for(j = 0; j < modifier_count; j++){
        item->modifier[j] = 0;
    }

    white_space();

    j = 0;
    while(b && index < length && j < modifier_count){
        if(buffer[index] == ','){
            index++;
            b = (item->modifier[j++] = modifier());
        }else{
            break;
        }
        white_space();
    }

    add(item);

    return b;
}
//------------------------------------------------------------------------------

bool Macro::line_center(){
    PrimitiveItem* item;

    int  j;
    bool b = true;

    white_space();

    const int modifier_count = 6;

    item = new PrimitiveItem;
    item->primitive      = Primitive::LineCenter;
    item->modifier_count = modifier_count;
    item->modifier       = new OperatorItem*[modifier_count];

    for(j = 0; j < modifier_count; j++){
        item->modifier[j] = 0;
    }

    white_space();

    j = 0;
    while(b && index < length && j < modifier_count){
        if(buffer[index] == ','){
            index++;
            b = (item->modifier[j++] = modifier());
        }else{
            break;
        }
        white_space();
    }

    add(item);

    return b;
}
//------------------------------------------------------------------------------

bool Macro::line_lower_left(){
    PrimitiveItem* item;

    int  j;
    bool b = true;

    white_space();

    const int modifier_count = 6;

    item = new PrimitiveItem;
    item->primitive      = Primitive::LineLowerLeft;
    item->modifier_count = modifier_count;
    item->modifier       = new OperatorItem*[modifier_count];

    for(j = 0; j < modifier_count; j++){
        item->modifier[j] = 0;
    }

    white_space();

    j = 0;
    while(b && index < length && j < modifier_count){
        if(buffer[index] == ','){
            index++;
            b = (item->modifier[j++] = modifier());
        }else{
            break;
        }
        white_space();
    }

    add(item);

    return b;
}
//------------------------------------------------------------------------------

bool Macro::outline(){
    PrimitiveItem* item;

    int  j;
    bool b = true;

    int modifier_count;
    int exposure;
    int N;

    white_space();

    if(index >= length)      return false;
    if(buffer[index] != ',') return false;
    index++;

    white_space();

    if(!integer(&exposure)){
        printf("Error: Integer exposure expected\n");
        return false;
    }

    white_space();

    if(index >= length)      return false;
    if(buffer[index] != ',') return false;
    index++;

    white_space();

    if(!integer(&N)){
        printf("Error: Integer number of outline points expected\n");
        return false;
    }

    modifier_count = 5 + 2*N;

    item = new PrimitiveItem;
    item->primitive      = Primitive::Outline;
    item->modifier_count = modifier_count;
    item->modifier       = new OperatorItem*[modifier_count];

    for(j = 0; j < modifier_count; j++){
        item->modifier[j] = 0;
    }

    item->modifier[0] = new OperatorItem;
    item->modifier[0]->operation = Operator::Literal;
    item->modifier[0]->value     = exposure;

    item->modifier[1] = new OperatorItem;
    item->modifier[1]->operation = Operator::Literal;
    item->modifier[1]->value     = N;

    white_space();

    j = 2;
    while(b && index < length && j < modifier_count){
        if(buffer[index] == ','){
            index++;
            b = (item->modifier[j++] = modifier());
        }else{
            break;
        }
        white_space();
    }

    add(item);

    return b;
}
//------------------------------------------------------------------------------

bool Macro::polygon(){
    PrimitiveItem* item;

    int  j;
    bool b = true;

    const int modifier_count = 6;

    item = new PrimitiveItem;
    item->primitive      = Primitive::Polygon;
    item->modifier_count = modifier_count;
    item->modifier       = new OperatorItem*[modifier_count];

    for(j = 0; j < modifier_count; j++){
        item->modifier[j] = 0;
    }

    white_space();

    j = 0;
    while(b && index < length && j < modifier_count){
        if(buffer[index] == ','){
            index++;
            b = (item->modifier[j++] = modifier());
        }else{
            break;
        }
        white_space();
    }

    add(item);

    return b;
}
//------------------------------------------------------------------------------

bool Macro::moire(){
    PrimitiveItem* item;

    int  j;
    bool b = true;

    const int modifier_count = 9;

    item = new PrimitiveItem;
    item->primitive      = Primitive::Moire;
    item->modifier_count = modifier_count;
    item->modifier       = new OperatorItem*[modifier_count];

    for(j = 0; j < modifier_count; j++){
        item->modifier[j] = 0;
    }

    white_space();

    j = 0;
    while(b && index < length && j < modifier_count){
        if(buffer[index] == ','){
            index++;
            b = (item->modifier[j++] = modifier());
        }else{
            break;
        }
        white_space();
    }

    add(item);

    return b;
}
//------------------------------------------------------------------------------

bool Macro::thermal(){
    PrimitiveItem* item;

    int  j;
    bool b = true;

    const int modifier_count = 6;

    item = new PrimitiveItem;
    item->primitive      = Primitive::Thermal;
    item->modifier_count = modifier_count;
    item->modifier       = new OperatorItem*[modifier_count];

    for(j = 0; j < modifier_count; j++){
        item->modifier[j] = 0;
    }

    white_space();

    j = 0;
    while(b && index < length && j < modifier_count){
        if(buffer[index] == ','){
            index++;
            b = (item->modifier[j++] = modifier());
        }else{
            break;
        }
        white_space();
    }

    add(item);

    return b;
}
//------------------------------------------------------------------------------

bool Macro::assignment(){
    PrimitiveItem* item;

    int var_index;

    if(!integer(&var_index)) return false;

    white_space();

    if(index > length)       return false;
    if(buffer[index] != '=') return false;
    index++;

    item = new PrimitiveItem;
    item->primitive      = Primitive::Assignment;
    item->modifier_count = 1;
    item->modifier       = new OperatorItem*[1];
    item->modifier[0]    = modifier();
    item->index          = var_index;

    if(!item->modifier[0]){
        delete item;
        return false;
    }

    white_space();

    add(item);

    return true;
}
//------------------------------------------------------------------------------

bool Macro::primitive(){
    int identifier;

    white_space();

    if(index >= length) return false;

    if(!integer(&identifier)){
        if(buffer[index] == '$'){
            index++;
            identifier = (int)Primitive::Assignment;
        }else{
            printf("Error: Macro primitive expected\n");
            return false;
        }
    };

    switch((Primitive)identifier){
        case Primitive::Comment:
            return comment();

        case Primitive::Circle:
            return circle();

        case Primitive::LineVector:
        case Primitive::LineVector2:
            return line_vector();

        case Primitive::LineCenter:
            return line_center();

        case Primitive::LineLowerLeft:
            return line_lower_left();

        case Primitive::EndOfFile:
            return true;

        case Primitive::Outline:
            return outline();

        case Primitive::Polygon:
            return polygon();

        case Primitive::Moire:
            return moire();

        case Primitive::Thermal:
            return thermal();

        case Primitive::Assignment:
            return assignment();

        default:
            printf("Error: Unknown Macro Primitive: %d\n", buffer[index]);
            return false;
    }

    printf("Error: End of block expected\n");
    return false;
}
//------------------------------------------------------------------------------

bool Macro::load_macro(const char* buffer, unsigned length, bool inches){
    Macro::buffer = buffer;
    Macro::length = length;
    Macro::inches = inches;
    Macro::index  = 0;

    if(!primitive())         return false;
    white_space();
    if(index >= length)      return false;
    if(buffer[index] != '*') return false;
    index++;
    white_space();

    while(primitive()){
        white_space();
        if(index >= length)      return false;
        if(buffer[index] != '*') return false;
        index++;
        white_space();
    }

    return index == length;
}
//------------------------------------------------------------------------------
