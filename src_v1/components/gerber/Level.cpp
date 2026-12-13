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

#include "gerber/Level.h"
using namespace gerber;
//------------------------------------------------------------------------------

#include <stdio.h>

#include "gerber/Aperture.h"
#include "gerber/Globals.h"

#include "toolbox/FancyPrint.h"
//------------------------------------------------------------------------------

static const double pi = 3.141592653589793238463;
//------------------------------------------------------------------------------

Level::Level(Level* previous_level, Unit units){
    name        = 0;
    render_list = 0;
    last_render = 0;
    next        = 0;

    current_aperture = 0;

    left   =  1e3;
    bottom =  1e3;
    right  = -1e3;
    top    = -1e3;

    count_x = count_y = 1;
    step_x  = step_y  = 0.0;

    path          = false;
    negative      = false;
    relative      = false;
    incremental   = false;
    multiquadrant = false;
    outline_fill  = false;

    f_x = f_y = p_x = p_y = X = Y = I = J = 0.0;

    this->units   = units;
    exposure      = Exposure::Off;
    interpolation = Interpolation::Linear;

    if(previous_level){
        set_name(previous_level->name);

        exposure         = previous_level->exposure;
        current_aperture = previous_level->current_aperture;

        multiquadrant = previous_level->multiquadrant;
        interpolation = previous_level->interpolation;
        p_x           = previous_level->p_x;
        p_y           = previous_level->p_y;
         X            = previous_level-> X;
         Y            = previous_level-> Y;

        count_x = previous_level->count_x;
        count_y = previous_level->count_y;
        step_x  = previous_level->step_x;
        step_y  = previous_level->step_y;

        negative = previous_level->negative;
        path     = previous_level->path;
    }
}
//------------------------------------------------------------------------------

Level::~Level(){
    Render* temp;

    if(next) delete next;

    while(render_list){
        temp        = render_list;
        render_list = render_list->next;
        delete temp;
    }

    if(name) delete[] name;
}
//------------------------------------------------------------------------------

void Level::set_name(const char* name){
    int j;

    if(this->name) delete this->name;
    if(!name){
        this->name = 0;
        return;
    }

    for(j = 0; name[j]; j++);
    this->name = new char[j+1];
    for(j = 0; name[j]; j++){;
        this->name[j] = name[j];
    }
    this->name[j] = 0;
}
//------------------------------------------------------------------------------

double Level::get_mm(double number){
    if(units == Unit::Inches) number *= 25.4;
    return number;
}
//------------------------------------------------------------------------------

void Level::add(Render* render){
    render->next = 0;

    if(render_list) last_render->next = render;
    else            render_list       = render;

    last_render = render;
}
//------------------------------------------------------------------------------

Render* Level::add_new(Command command){
    Render* temp = new Render;
    temp->command = command;
    add(temp);
    return temp;
}
//------------------------------------------------------------------------------

void Level::move(unsigned line_number){
    Render* temp;

    if(path){
        if(outline_fill){
            if(f_x != p_x || f_y != p_y){
                if(warnings) printf(
                    "Line %d - Warning: Deprecated feature: Open contours\n",
                    line_number
                );
                add_new(Command::Close);
            }
            temp = add_new(Command::Fill);
            temp->end.X = p_x;
            temp->end.Y = p_y;

        }else{
            temp = add_new(Command::Stroke);
            temp->end.X = p_x;
            temp->end.Y = p_y;
        }
    }

    path = false;

    f_x = get_mm(X);
    f_y = get_mm(Y);
    p_x = f_x;
    p_y = f_y;
}
//------------------------------------------------------------------------------

void Level::line(){
    Render* temp;

    double l, b, r, t;

    if(!path){
        l = p_x;
        b = p_y;
        r = p_x;
        t = p_y;

        if(current_aperture && !outline_fill){
            l += current_aperture->left;
            b += current_aperture->bottom;
            r += current_aperture->right;
            t += current_aperture->top;
        }

        if(left   > l) left   = l;
        if(bottom > b) bottom = b;
        if(right  < r) right  = r;
        if(top    < t) top    = t;

        temp = add_new(Command::BeginLine);
        temp->end.X = temp->X = p_x;
        temp->end.Y = temp->Y = p_y;

    }else{
        if(
            p_x == get_mm(X) && p_y == get_mm(Y) &&
            I   == 0.0       && J   == 0.0
        ) return;
    }
    path = true;

    switch(interpolation){
        case Interpolation::Linear:
            temp = add_new(Command::Line);
            temp->end.X = temp->X = get_mm(X);
            temp->end.Y = temp->Y = get_mm(Y);
            break;

        case Interpolation::Linear10X:
            temp = add_new(Command::Line);
            temp->end.X = temp->X = get_mm(X)*10.0;
            temp->end.Y = temp->Y = get_mm(Y)*10.0;
            break;

        case Interpolation::Linear0_1X:
            temp = add_new(Command::Line);
            temp->end.X = temp->X = get_mm(X)*0.1;
            temp->end.Y = temp->Y = get_mm(Y)*0.1;
            break;

        case Interpolation::Linear0_01X:
            temp = add_new(Command::Line);
            temp->end.X = temp->X = get_mm(X)*0.01;
            temp->end.Y = temp->Y = get_mm(Y)*0.01;
            break;

        case Interpolation::ClockwiseCircular:
        case Interpolation::CounterclockwiseCircular:
            arc();
            break;

        default:
            break;
    }

    p_x = get_mm(X);
    p_y = get_mm(Y);

    l = p_x;
    b = p_y;
    r = p_x;
    t = p_y;

    if(current_aperture && !outline_fill){
        l += current_aperture->left;
        b += current_aperture->bottom;
        r += current_aperture->right;
        t += current_aperture->top;
    }

    if(left   > l) left   = l;
    if(bottom > b) bottom = b;
    if(right  < r) right  = r;
    if(top    < t) top    = t;
}
//------------------------------------------------------------------------------

double Level::get_angle(
    double x1, double y1, // Start, relative to center
    double x2, double y2  // End, relative to center
){
    double a1 = atan2(y1, x1)*180.0/pi;
    double a2 = atan2(y2, x2)*180.0/pi;

    double a = a2 - a1; // [-360; 360]

    if(interpolation == Interpolation::ClockwiseCircular){ // CW
        while(a >= 0.0) a -= 360.0; // [-360; 0)
        if(!multiquadrant && a < -95.0) a += 360; // [-95; 265)
    }else{ // CCW
        while(a <= 0.0) a += 360.0; // (0; 360]
        if(!multiquadrant && a > 95.0) a -= 360; // (-265; 95]
    }

    if(multiquadrant){
        if(fabs(a) < 0.002){
            if(a >= 0.0) a += 360;
            else         a -= 360;
        }
    }

    return a;
}
//------------------------------------------------------------------------------

void Level::arc(){
    double x1, y1; // Start, relative to center
    double x2, y2; // End, relative to center
    double x3, y3; // Center

    double a, l, b, r, t;

    Render* temp;

    if(multiquadrant){
        x3 = p_x + get_mm(I);
        y3 = p_y + get_mm(J);

        x1 = p_x - x3;
        y1 = p_y - y3;
        x2 = get_mm(X) - x3;
        y2 = get_mm(Y) - y3;

    }else{
        int    t, T;
        double i[4], j[4], error, min_error;

        i[0] = get_mm(I); j[0] = get_mm(J);
        i[1] = -i[0]    ; j[1] =  j[0];
        i[2] = -i[0]    ; j[2] = -j[0];
        i[3] =  i[0]    ; j[3] = -j[0];

        // Find the best match for the centre coordinates
        // by minimising the error function.
        T = 0; min_error = 1.0 / 0.0;
        for(t = 0; t < 4; t++){
            x3 = p_x + i[t];
            y3 = p_y + j[t];

            x1 = p_x - x3;
            y1 = p_y - y3;
            x2 = get_mm(X) - x3;
            y2 = get_mm(Y) - y3;

            a = get_angle(x1, y1, x2, y2);
            if(interpolation == Interpolation::ClockwiseCircular){
                if(a > 0.0) continue;
            }else{ // CCW
                if(a < 0.0) continue;
            }

            error = fabs((x1*x1 + y1*y1) - (x2*x2 + y2*y2));
            if(error < min_error){
                T         = t;
                min_error = error;
            }
        }
        x3 = p_x + i[T];
        y3 = p_y + j[T];

        x1 = p_x - x3;
        y1 = p_y - y3;
        x2 = get_mm(X) - x3;
        y2 = get_mm(Y) - y3;
    }

    a = get_angle(x1, y1, x2, y2);

    temp = add_new(Command::Arc);
    temp->X = x3;
    temp->Y = y3;
    temp->A = a;
    temp->end.X = p_x = get_mm(X);
    temp->end.Y = p_y = get_mm(Y);

    // Calculate bounding box
    int    j;
    double x, y, d, dd, rad;

    rad = sqrt(x1*x1 + y1*y1); // Radius

    l = r = x3 + x1;
    b = t = y3 + y1;

    d  = atan2(y1, x1);
    dd = a * pi / 180e3;
    for(j = 0; j < 1000; j++){
        x = x3 + rad*cos(d);
        y = y3 + rad*sin(d);
        if(l > x) l = x;
        if(b > y) b = y;
        if(r < x) r = x;
        if(t < y) t = y;
        d += dd;
    }

    if(current_aperture && !outline_fill){
        l += current_aperture->left;
        b += current_aperture->bottom;
        r += current_aperture->right;
        t += current_aperture->top;
    }

    if(left   > l) left   = l;
    if(bottom > b) bottom = b;
    if(right  < r) right  = r;
    if(top    < t) top    = t;

    // I and J are cleared in GerberLevel::run()
}
//------------------------------------------------------------------------------

void Level::flash(){
    Render* temp;

    double l, b, r, t;

    // pX and pY set in call to Move()
    // pX = Get_mm(X);
    // pY = Get_mm(Y);

    temp = add_new(Command::Flash);
    temp->X = p_x;
    temp->Y = p_y;

    if(current_aperture){
        l = p_x + current_aperture->left;
        b = p_y + current_aperture->bottom;
        r = p_x + current_aperture->right;
        t = p_y + current_aperture->top;

        if(left   > l) left   = l;
        if(bottom > b) bottom = b;
        if(right  < r) right  = r;
        if(top    < t) top    = t;
    }
}
//------------------------------------------------------------------------------

void Level::aperture_select(Aperture* aperture, unsigned line_number){
    Render* temp;

    exposure = Exposure::Off;
    move(line_number);

    temp = add_new(Command::ApertureSelect);
    temp->aperture   = aperture;
    current_aperture = aperture;
}
//------------------------------------------------------------------------------

void Level::outline_begin(unsigned line_number){
    exposure = Exposure::Off;
    move(line_number);

    add_new(Command::BeginOutline);

    outline_fill = true;
}
//------------------------------------------------------------------------------

void Level::outline_end(unsigned line_number){
    exposure = Exposure::Off;
    move(line_number);

    add_new(Command::EndOutline);

    outline_fill = false;
}
//------------------------------------------------------------------------------

void Level::run(unsigned line_number){
    switch(exposure){
        case Exposure::On:
            line();
            break;

        case Exposure::Off:
            move(line_number);
            break;

        case Exposure::Flash:
            move(line_number);
            flash();
            exposure = Exposure::Off;
            break;

        default:
            break;
    }

    I = J = 0.0;
}
//------------------------------------------------------------------------------

Render* Level::render(){
    return render_list;
}
//------------------------------------------------------------------------------

void Level::Segment::add(Render* command){
    closed = false;

    if(last_command) last_command->next = command;
    else             command_list       = command;

    last_command = command;
}
//------------------------------------------------------------------------------

bool Level::Segment::is_closed(){
    if(closed) return true;
    if(!last_command) return false;

    check(command_list->command == Command::BeginLine);
    check(last_command->command == Command::Line ||
          last_command->command == Command::Arc  );

    if(last_command->end.X == command_list->X &&
       last_command->end.Y == command_list->Y){
        closed = true;
        return true;
    }
    return false;
}
//------------------------------------------------------------------------------

void swap(double& A, double& B){
    double T = A;
    A = B;
    B = T;
}
//------------------------------------------------------------------------------

void Level::Segment::reverse(){
    if(is_closed()) return; // Don't bother reversing closed loops
    if(!command_list) return;

    Render* old_list = command_list;
    command_list = last_command = 0;

    Render* begin_line = old_list;
    old_list = old_list->next;
    last_command = old_list;

    check(begin_line->command == Command::BeginLine);

    double X = begin_line->X;
    double Y = begin_line->Y;

    Render* command;
    while(old_list){
        command = old_list;
        old_list = old_list->next;
        command->next = 0;

        switch(command->command){
            case Command::Line:
                command->X = X;
                command->Y = Y;
                swap(X, command->end.X);
                swap(Y, command->end.Y);
                command->next = command_list;
                command_list  = command;
                break;

            case Command::Arc:
                command->A *= -1;
                swap(X, command->end.X);
                swap(Y, command->end.Y);
                command->next = command_list;
                command_list = command;
                break;

            default:
                check(false);
                delete command;
                break;
        }
    }
    begin_line->X = X;
    begin_line->Y = Y;
    begin_line->next = command_list;
    command_list = begin_line;
}
//------------------------------------------------------------------------------

void Level::Segment::isolate(){
    if(prev) prev->next = next;
    if(next) next->prev = prev;
    next = prev = 0;
}
//------------------------------------------------------------------------------

void Level::new_segment(){
    Segment* temp = new Segment;

    if(last_segment) last_segment->next = temp;
    else             segment_list       = temp;

    temp->prev   = last_segment;
    last_segment = temp;
}
//------------------------------------------------------------------------------

void Level::extract_segments(){
    Render* old_list = render_list;
    render_list = last_render = 0;

    bool is_outline = false;

    Render* command;

    while(old_list){
        command = old_list;
        old_list = old_list->next;
        command->next = 0;

        switch(command->command){
            case Command::BeginLine:
                if(is_outline){
                    add(command);
                }else{
                    new_segment();
                    last_segment->add(command);
                }
                break;

            case Command::Line:
                if(is_outline){
                    add(command);
                }else{
                    check(last_segment, new_segment());
                    last_segment->add(command);
                }
                break;

            case Command::Arc:
                if(is_outline){
                    add(command);
                }else{
                    check(last_segment, new_segment());
                    last_segment->add(command);
                }
                break;

            case Command::Stroke:
                check(is_outline == false);
                delete command;
                break;

            case Command::Close:
            case Command::Fill:
                check(is_outline == true);
                add(command);
                break;

            case Command::BeginOutline:
                is_outline = true;
                add(command);
                break;

            case Command::EndOutline:
                is_outline = false;
                add(command);
                break;

            case Command::ApertureSelect:
            case Command::Flash:
                delete command;
                break;

            case Command::Rectangle:
            case Command::Circle:
            case Command::Erase:
            default:
                check(false);
                delete command;
                break;
        }
    }
}
//------------------------------------------------------------------------------

Level::Segment* Level::find_neighbour(Segment* current){
    if(!current->command_list) return 0;
    if( current->is_closed() ) return 0;

    Segment* candidate = segment_list;

    while(candidate){
        if(candidate != current && candidate->command_list && !candidate->is_closed()){
            if(current->last_command->end.X == candidate->command_list->X &&
                  current->last_command->end.Y == candidate->command_list->Y ){
                return candidate;
            }
            if(current->last_command->end.X == candidate->last_command->end.X &&
                  current->last_command->end.Y == candidate->last_command->end.Y ){
                candidate->reverse();
                return candidate;
            }
        }
        candidate = candidate->next;
    }

    // No candidates found, but run the test again checking for near segments.
    // Points are considered the same if they are closer than 1 μm.
    // This is required because many Gerber generators make rounding errors.

    candidate = segment_list;
    double d_x, d_y;

    while(candidate){
        if(candidate != current && candidate->command_list && !candidate->is_closed()){
            d_x = fabs(current->last_command->end.X - candidate->command_list->X);
            d_y = fabs(current->last_command->end.Y - candidate->command_list->Y);
            if(d_x < 1e-3 && d_y < 1e-3 ){
                if(warnings) printf(
                    "Strokes2Fills - Warning: "
                    "Joining segments that are close, but not coincident:\n"
                    "    dX = %08.6lf mm (%07.5lf mil)\n"
                    "    dY = %08.6lf mm (%07.5lf mil)\n",
                    d_x, d_x/25.4e-3,
                    d_y, d_y/25.4e-3
                );
                return candidate;
            }
            d_x = fabs(current->last_command->end.X - candidate->last_command->end.X);
            d_y = fabs(current->last_command->end.Y - candidate->last_command->end.Y);
            if(d_x < 1e-3 && d_y < 1e-3 ){
                candidate->reverse();
                if(warnings) printf(
                    "Strokes2Fills - Warning: "
                    "Joining segments that are close, but not coincident:\n"
                    "    dX = %08.6lf mm (%07.5lf mil)\n"
                    "    dY = %08.6lf mm (%07.5lf mil)\n",
                    d_x, d_x/25.4e-3,
                    d_y, d_y/25.4e-3
                );
                return candidate;
            }
        }
        candidate = candidate->next;
    }
    return 0;
}
//------------------------------------------------------------------------------

void Level::join_segments(){
    Segment* current = segment_list;
    Render* begin_line;

    while(current){
        Segment* neighbour = find_neighbour(current);

        if(neighbour){
            if(segment_list == neighbour) segment_list = segment_list->next;
            if(last_segment == neighbour) last_segment = last_segment->prev;
            neighbour->isolate();

            begin_line = neighbour->command_list;
            neighbour->command_list = neighbour->command_list->next;
            delete begin_line;

            current->last_command->next = neighbour->command_list;
            current->last_command       = neighbour->last_command;
            delete neighbour;

        }else{
            current = current->next;
        }
    }
}
//------------------------------------------------------------------------------

void Level::add_segments(){
    Segment* temp;

    if(segment_list){
        add_new(Command::BeginOutline);

        while(segment_list){
            check(segment_list->command_list);
            check(segment_list->command_list->command == Command::BeginLine);

            last_render->next = segment_list->command_list;
            last_render       = segment_list->last_command;

            if(!segment_list->is_closed()) add_new(Command::Close);

            temp = segment_list;
            segment_list = segment_list->next;
            temp->isolate();
            delete temp;
        }
        last_segment = 0;

        add_new(Command::Fill);
        add_new(Command::EndOutline);
    }
}
//------------------------------------------------------------------------------

void Level::convert_strokes_to_fills(){
    extract_segments();
    join_segments();
    add_segments();
}
//------------------------------------------------------------------------------
