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

#include "Level.h"
using namespace gerber;
//------------------------------------------------------------------------------

#define pi 3.141592653589793238463
//------------------------------------------------------------------------------

Level::Level(Level* previousLevel, Unit units){
    name       = 0;
    renderList = 0;
    lastRender = 0;
    next       = 0;

    currentAperture = 0;

    left   =  1e3;
    bottom =  1e3;
    right  = -1e3;
    top    = -1e3;

    countX = countY = 1;
    stepX  = stepY  = 0.0;

    path          = false;
    negative      = false;
    relative      = false;
    incremental   = false;
    multiquadrant = false;
    outlineFill   = false;

    fX = fY = pX = pY = X = Y = I = J = 0.0;

    this->units   = units;
    exposure      = Exposure::Off;
    interpolation = Interpolation::Linear;

    if(previousLevel){
        setName(previousLevel->name);

        exposure        = previousLevel->exposure;
        currentAperture = previousLevel->currentAperture;

        multiquadrant = previousLevel->multiquadrant;
        interpolation = previousLevel->interpolation;
        pX            = previousLevel->pX;
        pY            = previousLevel->pY;
         X            = previousLevel-> X;
         Y            = previousLevel-> Y;

        countX = previousLevel->countX;
        countY = previousLevel->countY;
        stepX  = previousLevel->stepX;
        stepY  = previousLevel->stepY;

        negative = previousLevel->negative;
        path     = previousLevel->path;
    }
}
//------------------------------------------------------------------------------

Level::~Level(){
    Render* temp;

    if(next) delete next;

    while(renderList){
        temp       = renderList;
        renderList = renderList->next;
        delete temp;
    }

    if(name) delete[] name;
}
//------------------------------------------------------------------------------

void Level::setName(const char* name){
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

    if(renderList) lastRender->next = render;
    else           renderList       = render;

    lastRender = render;
}
//------------------------------------------------------------------------------

Render* Level::addNew(Command command){
    Render* temp = new Render;
    temp->command = command;
    add(temp);
    return temp;
}
//------------------------------------------------------------------------------

void Level::move(unsigned lineNumber){
    Render* temp;

    if(path){
        if(outlineFill){
            if(fX != pX || fY != pY){
                if(warnings) printf(
                    "Line %d - Warning: Deprecated feature: Open contours\n",
                    lineNumber
                );
                addNew(Command::Close);
            }
            temp = addNew(Command::Fill);
            temp->end.X = pX;
            temp->end.Y = pY;

        }else{
            temp = addNew(Command::Stroke);
            temp->end.X = pX;
            temp->end.Y = pY;
        }
    }

    path = false;

    fX = get_mm(X);
    fY = get_mm(Y);
    pX = fX;
    pY = fY;
}
//------------------------------------------------------------------------------

void Level::line(){
    Render* temp;

    double l, b, r, t;

    if(!path){
        l = pX;
        b = pY;
        r = pX;
        t = pY;

        if(currentAperture && !outlineFill){
            l += currentAperture->left;
            b += currentAperture->bottom;
            r += currentAperture->right;
            t += currentAperture->top;
        }

        if(left   > l) left   = l;
        if(bottom > b) bottom = b;
        if(right  < r) right  = r;
        if(top    < t) top    = t;

        temp = addNew(Command::BeginLine);
        temp->end.X = temp->X = pX;
        temp->end.Y = temp->Y = pY;

    }else{
        if(
            pX == get_mm(X) && pY == get_mm(Y) &&
            I  == 0.0       && J  == 0.0
        ) return;
    }
    path = true;

    switch(interpolation){
        case Interpolation::Linear:
            temp = addNew(Command::Line);
            temp->end.X = temp->X = get_mm(X);
            temp->end.Y = temp->Y = get_mm(Y);
            break;

        case Interpolation::Linear10X:
            temp = addNew(Command::Line);
            temp->end.X = temp->X = get_mm(X)*10.0;
            temp->end.Y = temp->Y = get_mm(Y)*10.0;
            break;

        case Interpolation::Linear0_1X:
            temp = addNew(Command::Line);
            temp->end.X = temp->X = get_mm(X)*0.1;
            temp->end.Y = temp->Y = get_mm(Y)*0.1;
            break;

        case Interpolation::Linear0_01X:
            temp = addNew(Command::Line);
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

    pX = get_mm(X);
    pY = get_mm(Y);

    l = pX;
    b = pY;
    r = pX;
    t = pY;

    if(currentAperture && !outlineFill){
        l += currentAperture->left;
        b += currentAperture->bottom;
        r += currentAperture->right;
        t += currentAperture->top;
    }

    if(left   > l) left   = l;
    if(bottom > b) bottom = b;
    if(right  < r) right  = r;
    if(top    < t) top    = t;
}
//------------------------------------------------------------------------------

double Level::getAngle(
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
        x3 = pX + get_mm(I);
        y3 = pY + get_mm(J);

        x1 = pX - x3;
        y1 = pY - y3;
        x2 = get_mm(X) - x3;
        y2 = get_mm(Y) - y3;

    }else{
        int    t, T;
        double i[4], j[4], error, minError;

        i[0] = get_mm(I); j[0] = get_mm(J);
        i[1] = -i[0]    ; j[1] =  j[0];
        i[2] = -i[0]    ; j[2] = -j[0];
        i[3] =  i[0]    ; j[3] = -j[0];

        // Find the best match for the centre coordinates
        // by minimising the error function.
        T = 0; minError = 1.0 / 0.0;
        for(t = 0; t < 4; t++){
            x3 = pX + i[t];
            y3 = pY + j[t];

            x1 = pX - x3;
            y1 = pY - y3;
            x2 = get_mm(X) - x3;
            y2 = get_mm(Y) - y3;

            a = getAngle(x1, y1, x2, y2);
            if(interpolation == Interpolation::ClockwiseCircular){
                if(a > 0.0) continue;
            }else{ // CCW
                if(a < 0.0) continue;
            }

            error = fabs((x1*x1 + y1*y1) - (x2*x2 + y2*y2));
            if(error < minError){
                T        = t;
                minError = error;
            }
        }
        x3 = pX + i[T];
        y3 = pY + j[T];

        x1 = pX - x3;
        y1 = pY - y3;
        x2 = get_mm(X) - x3;
        y2 = get_mm(Y) - y3;
    }

    a = getAngle(x1, y1, x2, y2);

    temp = addNew(Command::Arc);
    temp->X = x3;
    temp->Y = y3;
    temp->A = a;
    temp->end.X = pX = get_mm(X);
    temp->end.Y = pY = get_mm(Y);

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

    if(currentAperture && !outlineFill){
        l += currentAperture->left;
        b += currentAperture->bottom;
        r += currentAperture->right;
        t += currentAperture->top;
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

    temp = addNew(Command::Flash);
    temp->X = pX;
    temp->Y = pY;

    if(currentAperture){
        l = pX + currentAperture->left;
        b = pY + currentAperture->bottom;
        r = pX + currentAperture->right;
        t = pY + currentAperture->top;

        if(left   > l) left   = l;
        if(bottom > b) bottom = b;
        if(right  < r) right  = r;
        if(top    < t) top    = t;
    }
}
//------------------------------------------------------------------------------

void Level::apertureSelect(Aperture* aperture, unsigned lineNumber){
    Render* temp;

    exposure = Exposure::Off;
    move(lineNumber);

    temp = addNew(Command::ApertureSelect);
    temp->aperture  = aperture;
    currentAperture = aperture;
}
//------------------------------------------------------------------------------

void Level::outlineBegin(unsigned lineNumber){
    exposure = Exposure::Off;
    move(lineNumber);

    addNew(Command::BeginOutline);

    outlineFill = true;
}
//------------------------------------------------------------------------------

void Level::outlineEnd(unsigned lineNumber){
    exposure = Exposure::Off;
    move(lineNumber);

    addNew(Command::EndOutline);

    outlineFill = false;
}
//------------------------------------------------------------------------------

void Level::run(unsigned lineNumber){
    switch(exposure){
        case Exposure::On:
            line();
            break;

        case Exposure::Off:
            move(lineNumber);
            break;

        case Exposure::Flash:
            move(lineNumber);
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
    return renderList;
}
//------------------------------------------------------------------------------

void Level::Segment::add(Render* command){
    closed = false;

    if(lastCommand) lastCommand->next = command;
    else            commandList       = command;

    lastCommand = command;
}
//------------------------------------------------------------------------------

bool Level::Segment::isClosed(){
    if(closed) return true;
    if(!lastCommand) return false;

    assert(commandList->command == Command::BeginLine);
    assert(lastCommand->command == Command::Line ||
           lastCommand->command == Command::Arc  );

    if(lastCommand->end.X == commandList->X &&
       lastCommand->end.Y == commandList->Y){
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
    if(isClosed()) return; // Don't bother reversing closed loops
    if(!commandList) return;

    Render* oldList = commandList;
    commandList = lastCommand = 0;

    Render* beginLine = oldList;
    oldList = oldList->next;
    lastCommand = oldList;

    assert(beginLine->command == Command::BeginLine);

    double X = beginLine->X;
    double Y = beginLine->Y;

    Render* command;
    while(oldList){
        command = oldList;
        oldList = oldList->next;
        command->next = 0;

        switch(command->command){
            case Command::Line:
                command->X = X;
                command->Y = Y;
                swap(X, command->end.X);
                swap(Y, command->end.Y);
                command->next = commandList;
                commandList   = command;
                break;

            case Command::Arc:
                command->A *= -1;
                swap(X, command->end.X);
                swap(Y, command->end.Y);
                command->next = commandList;
                commandList = command;
                break;

            default:
                assert(false);
                delete command;
                break;
        }
    }
    beginLine->X = X;
    beginLine->Y = Y;
    beginLine->next = commandList;
    commandList = beginLine;
}
//------------------------------------------------------------------------------

void Level::Segment::isolate(){
    if(prev) prev->next = next;
    if(next) next->prev = prev;
    next = prev = 0;
}
//------------------------------------------------------------------------------

void Level::newSegment(){
    Segment* temp = new Segment;

    if(lastSegment) lastSegment->next = temp;
    else            segmentList       = temp;

    temp->prev  = lastSegment;
    lastSegment = temp;
}
//------------------------------------------------------------------------------

void Level::extractSegments(){
    Render* oldList = renderList;
    renderList = lastRender = 0;

    bool isOutline = false;

    Render* command;

    while(oldList){
        command = oldList;
        oldList = oldList->next;
        command->next = 0;

        switch(command->command){
            case Command::BeginLine:
                if(isOutline){
                    add(command);
                }else{
                    newSegment();
                    lastSegment->add(command);
                }
                break;

            case Command::Line:
                if(isOutline){
                    add(command);
                }else{
                    assert(lastSegment, newSegment());
                    lastSegment->add(command);
                }
                break;

            case Command::Arc:
                if(isOutline){
                    add(command);
                }else{
                    assert(lastSegment, newSegment());
                    lastSegment->add(command);
                }
                break;

            case Command::Stroke:
                assert(isOutline == false);
                delete command;
                break;

            case Command::Close:
            case Command::Fill:
                assert(isOutline == true);
                add(command);
                break;

            case Command::BeginOutline:
                isOutline = true;
                add(command);
                break;

            case Command::EndOutline:
                isOutline = false;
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
                assert(false);
                delete command;
                break;
        }
    }
}
//------------------------------------------------------------------------------

Level::Segment* Level::findNeighbour(Segment* current){
    if(!current->commandList) return 0;
    if( current->isClosed() ) return 0;

    Segment* candidate = segmentList;

    while(candidate){
        if(candidate != current && candidate->commandList && !candidate->isClosed()){
            if(current->lastCommand->end.X == candidate->commandList->X &&
                  current->lastCommand->end.Y == candidate->commandList->Y ){
                return candidate;
            }
            if(current->lastCommand->end.X == candidate->lastCommand->end.X &&
                  current->lastCommand->end.Y == candidate->lastCommand->end.Y ){
                candidate->reverse();
                return candidate;
            }
        }
        candidate = candidate->next;
    }

    // No candidates found, but run the test again checking for near segments.
    // Points are considered the same if they are closer than 1 μm.
    // This is required because many Gerber generators make rounding errors.

    candidate = segmentList;
    double dX, dY;

    while(candidate){
        if(candidate != current && candidate->commandList && !candidate->isClosed()){
            dX = fabs(current->lastCommand->end.X - candidate->commandList->X);
            dY = fabs(current->lastCommand->end.Y - candidate->commandList->Y);
            if(dX < 1e-3 && dY < 1e-3 ){
                if(warnings) printf(
                    "Strokes2Fills - Warning: "
                    "Joining segments that are close, but not coincident:\n"
                    "    dX = %08.6lf mm (%07.5lf mil)\n"
                    "    dY = %08.6lf mm (%07.5lf mil)\n",
                    dX, dX/25.4e-3,
                    dY, dY/25.4e-3
                );
                return candidate;
            }
            dX = fabs(current->lastCommand->end.X - candidate->lastCommand->end.X);
            dY = fabs(current->lastCommand->end.Y - candidate->lastCommand->end.Y);
            if(dX < 1e-3 && dY < 1e-3 ){
                candidate->reverse();
                if(warnings) printf(
                    "Strokes2Fills - Warning: "
                    "Joining segments that are close, but not coincident:\n"
                    "    dX = %08.6lf mm (%07.5lf mil)\n"
                    "    dY = %08.6lf mm (%07.5lf mil)\n",
                    dX, dX/25.4e-3,
                    dY, dY/25.4e-3
                );
                return candidate;
            }
        }
        candidate = candidate->next;
    }
    return 0;
}
//------------------------------------------------------------------------------

void Level::joinSegments(){
    Segment* current = segmentList;
    Render* beginLine;

    while(current){
        Segment* neighbour = findNeighbour(current);

        if(neighbour){
            if(segmentList == neighbour) segmentList = segmentList->next;
            if(lastSegment == neighbour) lastSegment = lastSegment->prev;
            neighbour->isolate();

            beginLine = neighbour->commandList;
            neighbour->commandList = neighbour->commandList->next;
            delete beginLine;

            current->lastCommand->next = neighbour->commandList;
            current->lastCommand       = neighbour->lastCommand;
            delete neighbour;

        }else{
            current = current->next;
        }
    }
}
//------------------------------------------------------------------------------

void Level::addSegments(){
    Segment* temp;

    if(segmentList){
        addNew(Command::BeginOutline);

        while(segmentList){
            assert(segmentList->commandList);
            assert(segmentList->commandList->command == Command::BeginLine);

            lastRender->next = segmentList->commandList;
            lastRender       = segmentList->lastCommand;

            if(!segmentList->isClosed()) addNew(Command::Close);

            temp = segmentList;
            segmentList = segmentList->next;
            temp->isolate();
            delete temp;
        }
        lastSegment = 0;

        addNew(Command::Fill);
        addNew(Command::EndOutline);
    }
}
//------------------------------------------------------------------------------

void Level::convertStrokesToFills(){
    extractSegments();
    joinSegments();
    addSegments();
}
//------------------------------------------------------------------------------
