//==============================================================================
// Copyright (C) John-Philip Taylor
// jpt13653903@gmail.com
//
// This file is part of Gerber2PDF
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

#include "Engine.h"
//------------------------------------------------------------------------------

using namespace std;
//------------------------------------------------------------------------------

Engine::Colour::Colour(){
    R = G = B = 0;
    C = M = Y = K = 0;
}
//------------------------------------------------------------------------------

void Engine::Colour::operator=(Colour& colour){
    useCMYK = colour.useCMYK;

    // RGB is part of the union
    C = colour.C;
    M = colour.M;
    Y = colour.Y;
    K = colour.K;
}
//------------------------------------------------------------------------------

bool Engine::Colour::operator== (Colour& colour){
    if(useCMYK){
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

Engine::OpaqueStack::OpaqueStack(double value, int& opaqueCount){
    string name;
    name.assign(1, 'O'), name.append(to_string(++opaqueCount));
    opaque = new pdf::Opaque(name.c_str());
    next   = 0;
    opaque->opacity(value);
}
//------------------------------------------------------------------------------

Engine::OpaqueStack::~OpaqueStack(){
    delete opaque;
    if(next) delete next;
}
//------------------------------------------------------------------------------

Engine::LevelForm::LevelForm(){
}
//------------------------------------------------------------------------------

Engine::LevelForm::~LevelForm(){
    if(level) delete level;
    if(next ) delete next;
}
//------------------------------------------------------------------------------

Engine::Layer::Layer(){
}
//------------------------------------------------------------------------------

Engine::Layer::~Layer(){
    if(filename) delete[] filename;
    if(form    ) delete   form;
    if(next    ) delete   next;
}
//------------------------------------------------------------------------------

Engine::Page::Page(Page* next, bool useCMYK){
    this->page     = new pdf::Page  (useCMYK);
    this->contents = new pdf::Contents(useCMYK);
    this->next     = next;
}
//------------------------------------------------------------------------------

Engine::Page::~Page(){
    delete page;
    delete contents;
    if(next) delete next;
}
//------------------------------------------------------------------------------

Engine::Outline::Outline(Outline* next){
    this->item = new pdf::OutlineItems;
    this->next = next;
}
//------------------------------------------------------------------------------

Engine::Outline::~Outline(){
    delete item;
    if(next) delete next;
}
//------------------------------------------------------------------------------

Engine::Engine(){
    light.R = 1.0; light.G = 1.0; light.B = 1.0; light.A = 0.0;
    dark .R = 0.0; dark .G = 0.0; dark .B = 0.0; dark .A = 1.0;

    opaque = new pdf::Opaque("Opaque");
    opaque->opacity(1.0);
    pdf.addIndirect(opaque);
}
//------------------------------------------------------------------------------

Engine::~Engine(){
    if(page   ) delete page;
    if(outline) delete outline;

    delete opaque;

    Aperture* tempApertureStack;

    while(apertureStack){
        tempApertureStack = apertureStack;
        apertureStack     = apertureStack->next;
        delete tempApertureStack->aperture;
        delete tempApertureStack;
    }

    if(layers     ) delete layers;
    if(levelStack ) delete levelStack;
    if(opaqueStack) delete opaqueStack;
}
//------------------------------------------------------------------------------

void Engine::drawAperture(
    pdf::Contents*  contents,
    gerber::Render* render,
    double left,
    double bottom,
    double right,
    double top
){
    struct Object{
        gerber::Render* start; // The first one
        gerber::Render* end;   // The one just after the last one
        Object        * next;
    };
    Object* objects = 0;
    Object* object;

    while(render){
        object = new Object;
        object->start = render;
        object->end   = 0;
        object->next  = objects;
        objects       = object;
        while(render){
            if(
                render->command == gerber::Command::Stroke ||
                render->command == gerber::Command::Fill   ||
                render->command == gerber::Command::Erase
            ){
                render = render->next;
                object->end = render;
                break;
            }
            render = render->next;
        }
    }

    contents->push    ();
    contents->lineCap (pdf::Contents::CapStyle::Round);
    contents->lineJoin(pdf::Contents::JoinStyle::Round);

    while(objects){
        object  = objects;
        objects = objects->next;

        render = object->start;
        while(render != object->end){
            switch(render->command){
                case gerber::Command::Rectangle:
                    contents->rectangle(render->X, render->Y, render->W, render->H);
                    break;

                case gerber::Command::Circle:
                    contents->circle(render->X, render->Y, render->W/2.0);
                    break;

                case gerber::Command::BeginLine:
                    contents->beginLine(render->X, render->Y);
                    break;

                case gerber::Command::Line:
                    contents->line(render->X, render->Y);
                    break;

                case gerber::Command::Arc:
                    contents->arc(render->X, render->Y, render->A);
                    break;

                case gerber::Command::Close:
                    contents->close();
                    break;

                case gerber::Command::Stroke:
                    contents->stroke();
                    break;

                case gerber::Command::Fill:
                    contents->fill();
                    break;

                case gerber::Command::Erase:
                    contents->beginLine(left , bottom);
                    contents->line     (left , top);
                    contents->line     (right, top);
                    contents->line     (right, bottom);
                    contents->close();
                    contents->clip();
                    break;

                default:
                    printf("Error: Unrecognised Aperture Render Command %d\n", (int)render->command);
                    break;
            }
            render = render->next;
        }
        delete object;
    }

    contents->pop();

    contents->deflate();
}
//------------------------------------------------------------------------------

void Engine::drawRectLine(
    pdf::Contents* contents,
    double x1, double y1, // Start
    double x2, double y2, // End
    double w , double h   // Rect Width; Height
){
    w /= 2.0;
    h /= 2.0;

    if(x2 > x1){
        if(y2 > y1){
            contents->beginLine(x1-w, y1-h);
            contents->     line(x1+w, y1-h);
            contents->     line(x2+w, y2-h);
            contents->     line(x2+w, y2+h);
            contents->     line(x2-w, y2+h);
            contents->     line(x1-w, y1+h);

        }else if(y1 > y2){
            contents->beginLine(x1-w, y1-h);
            contents->     line(x2-w, y2-h);
            contents->     line(x2+w, y2-h);
            contents->     line(x2+w, y2+h);
            contents->     line(x1+w, y1+h);
            contents->     line(x1-w, y1+h);

        }else{ // y1 = y2
            contents->beginLine(x1-w, y1-h);
            contents->     line(x2+w, y2-h);
            contents->     line(x2+w, y2+h);
            contents->     line(x1-w, y1+h);
        }

    }else if(x1 > x2){
        if(y2 > y1){
            contents->beginLine(x2-w, y2-h);
            contents->     line(x1-w, y1-h);
            contents->     line(x1+w, y1-h);
            contents->     line(x1+w, y1+h);
            contents->     line(x2+w, y2+h);
            contents->     line(x2-w, y2+h);

        }else if(y1 > y2){
            contents->beginLine(x2-w, y2-h);
            contents->     line(x2+w, y2-h);
            contents->     line(x1+w, y1-h);
            contents->     line(x1+w, y1+h);
            contents->     line(x1-w, y1+h);
            contents->     line(x2-w, y2+h);

        }else{ // y1 = y2
            contents->beginLine(x2-w, y2-h);
            contents->     line(x1+w, y1-h);
            contents->     line(x1+w, y1+h);
            contents->     line(x2-w, y2+h);
        }

    }else{ // x1 = x2
        if(y2 > y1){
            contents->beginLine(x1-w, y1-h);
            contents->     line(x1+w, y1-h);
            contents->     line(x2+w, y2+h);
            contents->     line(x2-w, y2+h);

        }else{ // y1 >= y2
            contents->beginLine(x2-w, y2-h);
            contents->     line(x2+w, y2-h);
            contents->     line(x1+w, y1+h);
            contents->     line(x1-w, y1+h);
        }
    }

    contents->close();
    contents->fill ();
}
//------------------------------------------------------------------------------

int Engine::renderLayer(
    pdf::Form*     form,
    pdf::Contents* contents,
    gerber::Level* level
){
    gerber::Render*   render   = 0;
    gerber::Aperture* aperture = 0;

    string    apertureName;
    Aperture* tempApertureStack;

    if(convertStrokesToFills) level->convertStrokesToFills();
    render = level->render();

    if(!render) return 0;

    contents->push();

    if(level->negative != negative){
        contents->opaque      (opaque);
        if(light.useCMYK){
            contents->strokeColour(light.C, light.M, light.Y, light.K);
            contents->fillColour  (light.C, light.M, light.Y, light.K);
        }else{
            contents->strokeColour(light.R, light.G, light.B);
            contents->fillColour  (light.R, light.G, light.B);
        }
    }

    while(render){
        switch(render->command){
            case gerber::Command::Rectangle:
                contents->rectangle(
                    render->X,
                    render->Y,
                    render->W,
                    render->H
                );
                break;

            case gerber::Command::Circle:
                contents->circle(render->X, render->Y, render->W/2.0);
                break;

            case gerber::Command::BeginLine:
                if(outlinePath){
                    contents->beginLine(render->X, render->Y);

                }else if(solidCircle){
                    contents->lineWidth(lineWidth);
                    contents->beginLine(render->X, render->Y);

                }else if(solidRectangle){
                    rectX = render->X;
                    rectY = render->Y;

                }else if(solidObround){
                    if(fabs(rectW - rectH) / lineWidth > 0.05){
                        printf(
                            "Error: Cannot convert obround (D%d) into circle "
                            "for rendering a path because the aspect ratio "
                            "is too far from unity\n", code
                        );
                        contents->pop();
                        return 1;
                    }
                    if(gerber::warnings) printf(
                        "Warning: Path from obround aperture (D%d) "
                        "modified to use fixed width\n", code
                    );
                    contents->lineWidth(lineWidth);
                    contents->beginLine(render->X, render->Y);

                }else{
                    printf(
                        "Error: Only solid circular or rectangular "
                        "apertures can be used for paths (D%d)\n", code
                    );
                    contents->pop();
                    return 1;
                }
                break;

            case gerber::Command::Line:
                if(outlinePath || solidCircle || solidObround){
                    contents->line(render->X, render->Y);

                }else if(solidRectangle){
                    drawRectLine(
                        contents,
                        rectX    , rectY,
                        render->X, render->Y,
                        rectW    , rectH
                    );
                    rectX = render->X;
                    rectY = render->Y;

                }else{
                    printf(
                        "Error: Only solid circular or rectangular "
                        "apertures can be used for paths (D%d)\n", code
                    );
                    contents->pop();
                    return 2;
                }
                break;

            case gerber::Command::Arc:
                if(outlinePath || solidCircle || solidObround){
                    contents->arcTo(render->X, render->Y, render->A, render->end.X, render->end.Y);

                }else{
                    printf(
                        "Error: Only solid circular apertures "
                        "can be used for arcs (D%d)\n", code
                    );
                    contents->pop();
                    return 3;
                }
                break;

            case gerber::Command::Flash:
                if(currentAperture){
                    contents->push();
                    contents->translate(render->X, render->Y);
                    contents->form(currentAperture);
                    contents->pop();
                }else{
                    printf("Error: No Aperture selected\n");
                    contents->pop();
                    return 4;
                }
                break;

            case gerber::Command::Close:
                contents->close();
                break;

            case gerber::Command::Stroke:
                contents->stroke();
                break;

            case gerber::Command::Fill:
                contents->fillEvenOdd();
                break;

            case gerber::Command::BeginOutline:
                outlinePath = true;
                break;

            case gerber::Command::EndOutline:
                outlinePath = false;
                break;

            case gerber::Command::ApertureSelect:
                aperture = render->aperture;
                if(aperture){
                    code           = aperture->code;

                    solidCircle    = aperture->solidCircle();
                    lineWidth      = aperture->right - aperture->left;

                    solidRectangle = aperture->solidRectangle();
                    rectW          = aperture->right - aperture->left;
                    rectH          = aperture->top   - aperture->bottom;

                    solidObround   = aperture->solidObround();
                    lineWidth      = fmax(rectW, rectH);

                    FormArray::iterator apertureForm = apertures.find(aperture->code);
                    if(apertureForm != apertures.end()){
                        currentAperture = apertureForm->second;
                    }else{
                        apertureName.assign(1, 'D');
                        apertureName.append(to_string(++apertureCount));
                        currentAperture = new pdf::Form(apertureName.c_str(), useCMYK);
                        currentAperture->bBox.set(
                            aperture->left,
                            aperture->bottom,
                            aperture->right,
                            aperture->top
                        );
                        currentAperture->update();
                        drawAperture(
                            currentAperture,
                            aperture->render(),
                            aperture->left,
                            aperture->bottom,
                            aperture->right,
                            aperture->top
                        );
                        form->resources.addForm      (currentAperture);
                        pdf.addIndirect              (currentAperture);
                        apertures[aperture->code]   = currentAperture;
                        tempApertureStack           = new Aperture;
                        tempApertureStack->aperture = currentAperture;
                        tempApertureStack->next     = apertureStack;
                        apertureStack               = tempApertureStack;
                    }
                }else{
                    printf("Error: Null Aperture\n");
                    contents->pop();
                    return 5;
                }
                break;

            default:
                break;
        }
        render = render->next;
    }

    contents->pop();
    return 0;
}
//------------------------------------------------------------------------------

Engine::Layer* Engine::newLayer(
    const char* filename,
    bool        convertStrokesToFills,
    Colour&     light
){
    static int gerberCount = 0;

    Layer* layer = new Layer;

    int j;
    for(j = 0; filename[j]; j++);
    layer->filename = new char[j+1];
    for(j = 0; filename[j]; j++) layer->filename[j] = filename[j];
    layer->filename[j] = 0;

    layer->convertStrokesToFills = convertStrokesToFills;
    layer->light                 = light;

    string formName;
    formName.assign(1, 'G');
    formName.append(to_string(++gerberCount));
    layer->form = new pdf::Form(formName.c_str(), useCMYK);

    layer->next = layers;
    layers      = layer;

    return layer;
}
//------------------------------------------------------------------------------

static bool stringsEqual(const char* s1, const char* s2){
    if(!s1 && !s2) return true;
    if(!s1 || !s2) return false;

    int j;
    for(j = 0; s1[j] && s2[j]; j++){
        if(s1[j] != s2[j]) return false;
    }
    if(s1[j] != s2[j]) return false;
    return true;
}
//------------------------------------------------------------------------------

Engine::Layer* Engine::findLayer(
    const char* filename,
    bool        convertStrokesToFills,
    Colour&     light
){
    Layer* layer = layers;
    while(layer){
        if(
            stringsEqual(layer->filename, filename) &&
            layer->convertStrokesToFills == convertStrokesToFills &&
            layer->light                 == light
        ) return layer;
        layer = layer->next;
    }
    return 0;
}
//------------------------------------------------------------------------------

void Engine::setMediaBox(
    Page*  page,
    double left,  double bottom, double right, double top
){
    if(!page->contents) return;

    double width  = right - left;
    double height = top - bottom;

    double paperWidth;
    double paperHeight;
    double delta;

    PageSize        pageSize    = this->pageSize;
    PageOrientation orientation = this->orientation;
    bool            scaleToFit  = this->scaleToFit;

    bool localOverride = false;
    if(page->pageSize != PageSize::Tight){
        pageSize      = page->pageSize;
        localOverride = true;
    }
    if(page->orientation != PageOrientation::Auto){
        orientation   = page->orientation;
        localOverride = true;
    }
    if(page->scaleToFit){
        scaleToFit    = true;
        localOverride = true;
    }

    if(pageSize == PageSize::Tight) return;

    if(localOverride && pageSize != PageSize::Extents){
        left   = page->page->mediaBox.left  .value;
        bottom = page->page->mediaBox.bottom.value;
        right  = page->page->mediaBox.right .value;
        top    = page->page->mediaBox.top   .value;
        width  = right - left;
        height = top - bottom;
    }

    if(orientation == PageOrientation::Auto){
        if(width > height) orientation = PageOrientation::Landscape;
        else               orientation = PageOrientation::Portrait;
    }

    // Centre on standard sizes
    switch(pageSize){
        case PageSize::A3:
            if(orientation == PageOrientation::Landscape){
                paperWidth  = 420/25.4*72.0;
                paperHeight = 297/25.4*72.0;
            }else{
                paperWidth  = 297/25.4*72.0;
                paperHeight = 420/25.4*72.0;
            }
            break;

        case PageSize::A4:
            if(orientation == PageOrientation::Landscape){
                paperWidth  = 297/25.4*72.0;
                paperHeight = 210/25.4*72.0;
            }else{
                paperWidth  = 210/25.4*72.0;
                paperHeight = 297/25.4*72.0;
            }
            break;

        case PageSize::Letter:
            if(orientation == PageOrientation::Landscape){
                paperWidth  = 11.0*72.0;
                paperHeight =  8.5*72.0;
            }else{
                paperWidth  =  8.5*72.0;
                paperHeight = 11.0*72.0;
            }
            break;

        default:
            paperWidth  = width;
            paperHeight = height;
            scaleToFit  = false;
    }

    if(scaleToFit){
        double scaleX = (paperWidth  - 10.0/25.4*72.0) / width  * 1.05;
        double scaleY = (paperHeight - 10.0/25.4*72.0) / height * 1.05;
        double scale  = scaleX;
        if(scaleX > scaleY) scale = scaleY;
        left   *= scale;
        bottom *= scale;
        right  *= scale;
        top    *= scale;
        width  *= scale;
        height *= scale;

        page->contents->prescale(scale, scale);
    }

    delta   = (paperWidth - width) / 2.0;
    left   -= delta;
    right  += delta;

    delta   = (paperHeight - height) / 2.0;
    bottom -= delta;
    top    += delta;

    page->contents->pretranslate(-left, -bottom);
    page->page->mediaBox.set(0, 0, right-left, top-bottom);
}
//------------------------------------------------------------------------------

int Engine::run(const char* fileName, const char* title){
    int    j;
    bool   reusing = false;
    double x, y, w, h, w2, h2;

    Layer* layer;
    string levelName;

    // gerber Variables and Structures
    Gerber      gerber;
    gerber::Level* level;

    LevelForm* tempLevelStack;

    layer = findLayer(fileName, convertStrokesToFills, light);
    if(layer){
        printf("\nInfo: Using previous conversion of %s\n", fileName);
        reusing = true;

    }else{
        layer = newLayer(fileName, convertStrokesToFills, light);
        layer->title.assign(title);

        printf("\nInfo: Converting %s\n", fileName);

        gerber.clear();
        if(!gerber.loadGerber(fileName)){
            printf("Info: There were errors while reading the gerber\n");
            convertStrokesToFills = false;
            return 0;
        }
        if(!nameIsFilename && gerber.name){
            layer->title.assign(gerber.name);
        }else{
            for(
                j  =      layer->title.length()-1;
                j >= 0 && layer->title[j] != '\\';
                j--
            );
            layer->title.assign(layer->title.c_str() + j+1);
        }
        layer->left     = gerber.left;
        layer->bottom   = gerber.bottom;
        layer->right    = gerber.right;
        layer->top      = gerber.top;
        layer->negative = gerber.negative;

        layer->form->bBox.set(
            layer->left,
            layer->bottom,
            layer->right,
            layer->top
        );
    }

    // Write the PDF
    if(!thePage || newPage || !combine){
        page              = new Page(page, useCMYK);
        thePage           = page->page;
        thePageUsed       = false;
        page->pageSize    = nextPageSize;
        page->orientation = nextOrientation;
        page->scaleToFit  = nextScaleToFit;
        nextPageSize      = PageSize::Tight;
        nextOrientation   = PageOrientation::Auto;
        nextScaleToFit    = false;
    }
    newPage = false;

    outline = new Outline(outline);
    outline->item->title.setUnicode(layer->title.c_str());
    outline->item->destFit         (thePage);
    pdf           .addIndirect     (outline->item);
    outlines      .addChild        (outline->item);

    if(!thePageUsed){
        theContents = page->contents;
        thePage->contents   (theContents);
        pdf     .addIndirect(thePage    );
        pdf     .addIndirect(theContents);
        pages   .addChild   (thePage    );
        pageCount++;

        thePage->resources.addOpaque(opaque);

        theContents->lineCap (pdf::Contents::CapStyle::Round);
        theContents->lineJoin(pdf::Contents::JoinStyle::Round);
        theContents->use_mm();

        thePageUsed = true;

        thePageLeft   =  1e100;
        thePageBottom =  1e100;
        thePageRight  = -1e100;
        thePageTop    = -1e100;

        if(light.A > 0.5){
            theContents->push();
                if(light.useCMYK){
                    theContents->strokeColour(light.C, light.M, light.Y, light.K);
                    theContents->fillColour  (light.C, light.M, light.Y, light.K);
                }else{
                    theContents->strokeColour(light.R, light.G, light.B);
                    theContents->fillColour  (light.R, light.G, light.B);
                }

                theContents->opaque(opaque);

                theContents->rectangle(-1e6, -1e6, 2e6, 2e6);
                theContents->fill();
            theContents->pop();
        }
    }

    x  =      (layer->right + layer->left  )/2.0;
    y  =      (layer->top   + layer->bottom)/2.0;
    w  = 1.05*(layer->right - layer->left  );
    h  = 1.05*(layer->top   - layer->bottom);
    w2 = w/2.0;
    h2 = h/2.0;

    if(mirror){
        if(thePageLeft  > -x-w2) thePageLeft  = -x-w2;
        if(thePageRight < -x+w2) thePageRight = -x+w2;
    }else{
        if(thePageLeft  > x-w2) thePageLeft  = x-w2;
        if(thePageRight < x+w2) thePageRight = x+w2;
    }
    if(thePageBottom > y-h2) thePageBottom = y-h2;
    if(thePageTop    < y+h2) thePageTop    = y+h2;
    thePage->mediaBox.set_mm(
        thePageLeft,
        thePageBottom,
        thePageRight,
        thePageTop
    );

    if(layer->negative){
        theContents->push();
            if(dark.useCMYK){
                theContents->strokeColour(dark.C, dark.M, dark.Y, dark.K);
                theContents->fillColour  (dark.C, dark.M, dark.Y, dark.K);
            }else{
                theContents->strokeColour(dark.R, dark.G, dark.B);
                theContents->fillColour  (dark.R, dark.G, dark.B);
            }

            if(dark.A == 1.0){
                theContents->opaque(opaque);
            }else{
                OpaqueStack* tempOpaque = new OpaqueStack(dark.A, opaqueCount);
                tempOpaque->next = opaqueStack;
                opaqueStack      = tempOpaque;
                pdf.addIndirect(tempOpaque->opaque);
                thePage->resources.addOpaque(tempOpaque->opaque);
                theContents->opaque(tempOpaque->opaque);
            }

            theContents->rectangle(x-w2-1e6, y-h2-1e6, w+2e6, h+2e6);
            theContents->fill();
        theContents->pop();
    }

    if(!reusing){
        apertures.clear();

        negative = layer->negative;

        level = gerber.levels;
        while(level){
            if(!level->render()){
                level = level->next;
                continue;
            }

            if(level->countX > 1 ||
               level->countY > 1 ){
                levelName.assign(1, 'L');
                levelName.append(to_string(++levelCount));
                tempLevelStack        = new LevelForm;
                tempLevelStack->level = new pdf::Form(levelName.c_str(), useCMYK);
                tempLevelStack->next  = levelStack;
                levelStack            = tempLevelStack;

                levelStack->level->bBox.set(
                    level->left,
                    level->bottom,
                    level->right,
                    level->top
                );

                levelStack->level->resources.addOpaque(opaque);
                apertures.clear();
                int result = renderLayer(levelStack->level, levelStack->level, level);
                if(result) return result;

                layer->form->push();

                int x, y;
                for(y = 0; y < level->countY; y++){
                    for(x = 0; x < level->countX; x++){
                        layer->form->form(levelStack->level);
                        layer->form->translate(level->stepX, 0.0);
                    }
                    layer->form->translate(
                        level->stepX * -level->countX,
                        level->stepY);
                }

                layer->form->pop();

                layer->form->resources.addForm(levelStack->level);
                pdf         .addIndirect      (levelStack->level);

                levelStack->level->deflate();
                levelStack->level->update();

            }else{
                layer->form->resources.addOpaque(opaque);
                int result = renderLayer(layer->form, layer->form, level);
                if(result) return result;
            }

            level = level->next;
        }
        layer->form->update();
        layer->form->deflate();
        pdf.addIndirect(layer->form);
    }
    thePage->resources.addForm(layer->form);
    thePage->update();
    if(dark.useCMYK){
        theContents->strokeColour(dark.C, dark.M, dark.Y, dark.K);
        theContents->fillColour  (dark.C, dark.M, dark.Y, dark.K);
    }else{
        theContents->strokeColour(dark.R, dark.G, dark.B);
        theContents->fillColour  (dark.R, dark.G, dark.B);
    }

    theContents->push();
        if(dark.A == 1.0){
            theContents->opaque(opaque);
        }else{
            OpaqueStack* tempOpaque = new OpaqueStack(dark.A, opaqueCount);
            tempOpaque->next = opaqueStack;
            opaqueStack      = tempOpaque;
            pdf.addIndirect(tempOpaque->opaque);
            thePage->resources.addOpaque(tempOpaque->opaque);
            theContents->opaque(tempOpaque->opaque);
        }

        if(mirror) theContents->scale(-1, 1);
        theContents->form(layer->form);
    theContents->pop();

    convertStrokesToFills = false;

    return 0;
}
//------------------------------------------------------------------------------

void Engine::finish(const char* outputFileName){
    Page* thisPage;

    double left   =  1e100;
    double bottom =  1e100;
    double right  = -1e100;
    double top    = -1e100;

    // Calculate the extents
    thisPage = page;
    while(thisPage){
        if(thisPage->page->mediaBox.left  .value < thisPage->page->mediaBox.right.value &&
           thisPage->page->mediaBox.bottom.value < thisPage->page->mediaBox.top  .value ){
            if(left   > thisPage->page->mediaBox.left  .value)
               left   = thisPage->page->mediaBox.left  .value;
            if(bottom > thisPage->page->mediaBox.bottom.value)
               bottom = thisPage->page->mediaBox.bottom.value;
            if(right  < thisPage->page->mediaBox.right .value)
               right  = thisPage->page->mediaBox.right .value;
            if(top    < thisPage->page->mediaBox.top   .value)
               top    = thisPage->page->mediaBox.top   .value;
        }
        thisPage = thisPage->next;
    }

    thisPage = page;
    while(thisPage){
        setMediaBox(thisPage, left, bottom, right, top);
        thisPage = thisPage->next;
    }

    thisPage = page;
    while(thisPage){
        if(thisPage->contents) thisPage->contents->deflate();
        thisPage = thisPage->next;
    }

    if(pageCount){
        pdf.addIndirect(&pages);
        pdf.addIndirect(&outlines);

        pdf.catalogue.setPages   (&pages);
        pdf.catalogue.setOutlines(&outlines);

        pdf.author.set("gerber2pdf");

        printf("\nInfo: Writing %s\n", outputFileName);
        pdf.writePDF(outputFileName);

    }else{
        printf("Info: No pages to write\n");
    }
}
//------------------------------------------------------------------------------
