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

#include "Gerber.h"
#include "gerber/Globals.h"
//------------------------------------------------------------------------------

using namespace std;
//------------------------------------------------------------------------------

Engine::Colour::Colour(){
    R = G = B = 0;
    C = M = Y = K = 0;
}
//------------------------------------------------------------------------------

void Engine::Colour::operator=(Colour& colour){
    use_cmyk = colour.use_cmyk;

    // RGB is part of the union
    C = colour.C;
    M = colour.M;
    Y = colour.Y;
    K = colour.K;
}
//------------------------------------------------------------------------------

bool Engine::Colour::operator== (Colour& colour){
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

Engine::OpaqueStack::OpaqueStack(double value, int& opaque_count){
    string name;
    name.assign(1, 'O'), name.append(to_string(++opaque_count));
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

Engine::Page::Page(Page* next, bool use_cmyk){
    this->page     = new pdf::Page  (use_cmyk);
    this->contents = new pdf::Contents(use_cmyk);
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
    pdf.add_indirect(opaque);
}
//------------------------------------------------------------------------------

Engine::~Engine(){
    if(page   ) delete page;
    if(outline) delete outline;

    delete opaque;

    Aperture* temp_aperture_stack;

    while(aperture_stack){
        temp_aperture_stack = aperture_stack;
        aperture_stack      = aperture_stack->next;
        delete temp_aperture_stack->aperture;
        delete temp_aperture_stack;
    }

    if(layers      ) delete layers;
    if(level_stack ) delete level_stack;
    if(opaque_stack) delete opaque_stack;
}
//------------------------------------------------------------------------------

void Engine::draw_aperture(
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

    contents->push     ();
    contents->line_cap (pdf::Contents::CapStyle::Round);
    contents->line_join(pdf::Contents::JoinStyle::Round);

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
                    contents->begin_line(render->X, render->Y);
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
                    contents->begin_line(left , bottom);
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

void Engine::draw_rect_line(
    pdf::Contents* contents,
    double x1, double y1, // Start
    double x2, double y2, // End
    double w , double h   // Rect Width; Height
){
    w /= 2.0;
    h /= 2.0;

    if(x2 > x1){
        if(y2 > y1){
            contents->begin_line(x1-w, y1-h);
            contents->     line(x1+w, y1-h);
            contents->     line(x2+w, y2-h);
            contents->     line(x2+w, y2+h);
            contents->     line(x2-w, y2+h);
            contents->     line(x1-w, y1+h);

        }else if(y1 > y2){
            contents->begin_line(x1-w, y1-h);
            contents->     line(x2-w, y2-h);
            contents->     line(x2+w, y2-h);
            contents->     line(x2+w, y2+h);
            contents->     line(x1+w, y1+h);
            contents->     line(x1-w, y1+h);

        }else{ // y1 = y2
            contents->begin_line(x1-w, y1-h);
            contents->     line(x2+w, y2-h);
            contents->     line(x2+w, y2+h);
            contents->     line(x1-w, y1+h);
        }

    }else if(x1 > x2){
        if(y2 > y1){
            contents->begin_line(x2-w, y2-h);
            contents->     line(x1-w, y1-h);
            contents->     line(x1+w, y1-h);
            contents->     line(x1+w, y1+h);
            contents->     line(x2+w, y2+h);
            contents->     line(x2-w, y2+h);

        }else if(y1 > y2){
            contents->begin_line(x2-w, y2-h);
            contents->     line(x2+w, y2-h);
            contents->     line(x1+w, y1-h);
            contents->     line(x1+w, y1+h);
            contents->     line(x1-w, y1+h);
            contents->     line(x2-w, y2+h);

        }else{ // y1 = y2
            contents->begin_line(x2-w, y2-h);
            contents->     line(x1+w, y1-h);
            contents->     line(x1+w, y1+h);
            contents->     line(x2-w, y2+h);
        }

    }else{ // x1 = x2
        if(y2 > y1){
            contents->begin_line(x1-w, y1-h);
            contents->     line(x1+w, y1-h);
            contents->     line(x2+w, y2+h);
            contents->     line(x2-w, y2+h);

        }else{ // y1 >= y2
            contents->begin_line(x2-w, y2-h);
            contents->     line(x2+w, y2-h);
            contents->     line(x1+w, y1+h);
            contents->     line(x1-w, y1+h);
        }
    }

    contents->close();
    contents->fill ();
}
//------------------------------------------------------------------------------

int Engine::render_layer(
    pdf::Form*     form,
    pdf::Contents* contents,
    gerber::Level* level
){
    gerber::Render*   render   = 0;
    gerber::Aperture* aperture = 0;

    string    aperture_name;
    Aperture* temp_aperture_stack;

    if(convert_strokes_to_fills) level->convert_strokes_to_fills();
    render = level->render();

    if(!render) return 0;

    contents->push();

    if(level->negative != negative){
        contents->opaque      (opaque);
        if(light.use_cmyk){
            contents->stroke_colour(light.C, light.M, light.Y, light.K);
            contents->fill_colour  (light.C, light.M, light.Y, light.K);
        }else{
            contents->stroke_colour(light.R, light.G, light.B);
            contents->fill_colour  (light.R, light.G, light.B);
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
                if(outline_path){
                    contents->begin_line(render->X, render->Y);

                }else if(solid_circle){
                    contents->line_width(line_width);
                    contents->begin_line(render->X, render->Y);

                }else if(solid_rectangle){
                    rect_x = render->X;
                    rect_y = render->Y;

                }else if(solid_obround){
                    if(fabs(rect_w - rect_h) / line_width > 0.05){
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
                    contents->line_width(line_width);
                    contents->begin_line(render->X, render->Y);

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
                if(outline_path || solid_circle || solid_obround){
                    contents->line(render->X, render->Y);

                }else if(solid_rectangle){
                    draw_rect_line(
                        contents,
                        rect_x    , rect_y,
                        render->X, render->Y,
                        rect_w    , rect_h
                    );
                    rect_x = render->X;
                    rect_y = render->Y;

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
                if(outline_path || solid_circle || solid_obround){
                    contents->arc_to(render->X, render->Y, render->A, render->end.X, render->end.Y);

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
                if(current_aperture){
                    contents->push();
                    contents->translate(render->X, render->Y);
                    contents->form(current_aperture);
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
                contents->fill_even_odd();
                break;

            case gerber::Command::BeginOutline:
                outline_path = true;
                break;

            case gerber::Command::EndOutline:
                outline_path = false;
                break;

            case gerber::Command::ApertureSelect:
                aperture = render->aperture;
                if(aperture){
                    code           = aperture->code;

                    solid_circle    = aperture->solid_circle();
                    line_width      = aperture->right - aperture->left;

                    solid_rectangle = aperture->solid_rectangle();
                    rect_w          = aperture->right - aperture->left;
                    rect_h          = aperture->top   - aperture->bottom;

                    solid_obround   = aperture->solid_obround();
                    line_width      = fmax(rect_w, rect_h);

                    FormArray::iterator aperture_form = apertures.find(aperture->code);
                    if(aperture_form != apertures.end()){
                        current_aperture = aperture_form->second;
                    }else{
                        aperture_name.assign(1, 'D');
                        aperture_name.append(to_string(++aperture_count));
                        current_aperture = new pdf::Form(aperture_name.c_str(), use_cmyk);
                        current_aperture->bbox.set(
                            aperture->left,
                            aperture->bottom,
                            aperture->right,
                            aperture->top
                        );
                        current_aperture->update();
                        draw_aperture(
                            current_aperture,
                            aperture->render(),
                            aperture->left,
                            aperture->bottom,
                            aperture->right,
                            aperture->top
                        );
                        form->resources.add_form      (current_aperture);
                        pdf.add_indirect              (current_aperture);
                        apertures[aperture->code]     = current_aperture;
                        temp_aperture_stack           = new Aperture;
                        temp_aperture_stack->aperture = current_aperture;
                        temp_aperture_stack->next     = aperture_stack;
                        aperture_stack                = temp_aperture_stack;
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

Engine::Layer* Engine::new_layer(
    const char* filename,
    bool        convert_strokes_to_fills,
    Colour&     light
){
    static int gerber_count = 0;

    Layer* layer = new Layer;

    int j;
    for(j = 0; filename[j]; j++);
    layer->filename = new char[j+1];
    for(j = 0; filename[j]; j++) layer->filename[j] = filename[j];
    layer->filename[j] = 0;

    layer->convert_strokes_to_fills = convert_strokes_to_fills;
    layer->light                    = light;

    string form_name;
    form_name.assign(1, 'G');
    form_name.append(to_string(++gerber_count));
    layer->form = new pdf::Form(form_name.c_str(), use_cmyk);

    layer->next = layers;
    layers      = layer;

    return layer;
}
//------------------------------------------------------------------------------

static bool strings_equal(const char* s1, const char* s2){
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

Engine::Layer* Engine::find_layer(
    const char* filename,
    bool        convert_strokes_to_fills,
    Colour&     light
){
    Layer* layer = layers;
    while(layer){
        if(
            strings_equal(layer->filename, filename) &&
            layer->convert_strokes_to_fills == convert_strokes_to_fills &&
            layer->light                    == light
        ) return layer;
        layer = layer->next;
    }
    return 0;
}
//------------------------------------------------------------------------------

void Engine::set_media_box(
    Page*  page,
    double left,  double bottom, double right, double top
){
    if(!page->contents) return;

    double width  = right - left;
    double height = top - bottom;

    double paper_width;
    double paper_height;
    double delta;

    PageSize        page_size    = this->page_size;
    PageOrientation orientation  = this->orientation;
    bool            scale_to_fit = this->scale_to_fit;

    bool local_override = false;
    if(page->page_size != PageSize::Tight){
        page_size      = page->page_size;
        local_override = true;
    }
    if(page->orientation != PageOrientation::Auto){
        orientation    = page->orientation;
        local_override = true;
    }
    if(page->scale_to_fit){
        scale_to_fit   = true;
        local_override = true;
    }

    if(page_size == PageSize::Tight) return;

    if(local_override && page_size != PageSize::Extents){
        left   = page->page->media_box.left  .value;
        bottom = page->page->media_box.bottom.value;
        right  = page->page->media_box.right .value;
        top    = page->page->media_box.top   .value;
        width  = right - left;
        height = top - bottom;
    }

    if(orientation == PageOrientation::Auto){
        if(width > height) orientation = PageOrientation::Landscape;
        else               orientation = PageOrientation::Portrait;
    }

    // Centre on standard sizes
    switch(page_size){
        case PageSize::A3:
            if(orientation == PageOrientation::Landscape){
                paper_width  = 420/25.4*72.0;
                paper_height = 297/25.4*72.0;
            }else{
                paper_width  = 297/25.4*72.0;
                paper_height = 420/25.4*72.0;
            }
            break;

        case PageSize::A4:
            if(orientation == PageOrientation::Landscape){
                paper_width  = 297/25.4*72.0;
                paper_height = 210/25.4*72.0;
            }else{
                paper_width  = 210/25.4*72.0;
                paper_height = 297/25.4*72.0;
            }
            break;

        case PageSize::Letter:
            if(orientation == PageOrientation::Landscape){
                paper_width  = 11.0*72.0;
                paper_height =  8.5*72.0;
            }else{
                paper_width  =  8.5*72.0;
                paper_height = 11.0*72.0;
            }
            break;

        default:
            paper_width  = width;
            paper_height = height;
            scale_to_fit = false;
    }

    if(scale_to_fit){
        double scale_x = (paper_width  - 10.0/25.4*72.0) / width  * 1.05;
        double scale_y = (paper_height - 10.0/25.4*72.0) / height * 1.05;
        double scale   = scale_x;
        if(scale_x > scale_y) scale = scale_y;
        left   *= scale;
        bottom *= scale;
        right  *= scale;
        top    *= scale;
        width  *= scale;
        height *= scale;

        page->contents->prescale(scale, scale);
    }

    delta   = (paper_width - width) / 2.0;
    left   -= delta;
    right  += delta;

    delta   = (paper_height - height) / 2.0;
    bottom -= delta;
    top    += delta;

    page->contents->pretranslate(-left, -bottom);
    page->page->media_box.set(0, 0, right-left, top-bottom);
}
//------------------------------------------------------------------------------

int Engine::run(const char* file_name, const char* title){
    int    j;
    bool   reusing = false;
    double x, y, w, h, w2, h2;

    Layer* layer;
    string level_name;

    // gerber Variables and Structures
    Gerber      gerber;
    gerber::Level* level;

    LevelForm* temp_level_stack;

    layer = find_layer(file_name, convert_strokes_to_fills, light);
    if(layer){
        printf("\nInfo: Using previous conversion of %s\n", file_name);
        reusing = true;

    }else{
        layer = new_layer(file_name, convert_strokes_to_fills, light);
        layer->title.assign(title);

        printf("\nInfo: Converting %s\n", file_name);

        gerber.clear();
        if(!gerber.load_gerber(file_name)){
            printf("Info: There were errors while reading the gerber\n");
            convert_strokes_to_fills = false;
            return 0;
        }
        if(!name_is_filename && gerber.name){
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

        layer->form->bbox.set(
            layer->left,
            layer->bottom,
            layer->right,
            layer->top
        );
    }

    // Write the PDF
    if(!the_page || new_page || !combine){
        page               = new Page(page, use_cmyk);
        the_page           = page->page;
        the_page_used      = false;
        page->page_size    = next_page_size;
        page->orientation  = next_orientation;
        page->scale_to_fit = next_scale_to_fit;
        next_page_size     = PageSize::Tight;
        next_orientation   = PageOrientation::Auto;
        next_scale_to_fit  = false;
    }
    new_page = false;

    outline = new Outline(outline);
    outline->item->title.set_unicode(layer->title.c_str());
    outline->item->dest_fit         (the_page);
    pdf           .add_indirect     (outline->item);
    outlines      .add_child        (outline->item);

    if(!the_page_used){
        the_contents = page->contents;
        the_page->contents   (the_contents);
        pdf     .add_indirect(the_page    );
        pdf     .add_indirect(the_contents);
        pages   .add_child   (the_page    );
        page_count++;

        the_page->resources.add_opaque(opaque);

        the_contents->line_cap (pdf::Contents::CapStyle::Round);
        the_contents->line_join(pdf::Contents::JoinStyle::Round);
        the_contents->use_mm();

        the_page_used = true;

        the_page_left   =  1e100;
        the_page_bottom =  1e100;
        the_page_right  = -1e100;
        the_page_top    = -1e100;

        if(light.A > 0.5){
            the_contents->push();
                if(light.use_cmyk){
                    the_contents->stroke_colour(light.C, light.M, light.Y, light.K);
                    the_contents->fill_colour  (light.C, light.M, light.Y, light.K);
                }else{
                    the_contents->stroke_colour(light.R, light.G, light.B);
                    the_contents->fill_colour  (light.R, light.G, light.B);
                }

                the_contents->opaque(opaque);

                the_contents->rectangle(-1e6, -1e6, 2e6, 2e6);
                the_contents->fill();
            the_contents->pop();
        }
    }

    x  =      (layer->right + layer->left  )/2.0;
    y  =      (layer->top   + layer->bottom)/2.0;
    w  = 1.05*(layer->right - layer->left  );
    h  = 1.05*(layer->top   - layer->bottom);
    w2 = w/2.0;
    h2 = h/2.0;

    if(mirror){
        if(the_page_left  > -x-w2) the_page_left  = -x-w2;
        if(the_page_right < -x+w2) the_page_right = -x+w2;
    }else{
        if(the_page_left  > x-w2) the_page_left  = x-w2;
        if(the_page_right < x+w2) the_page_right = x+w2;
    }
    if(the_page_bottom > y-h2) the_page_bottom = y-h2;
    if(the_page_top    < y+h2) the_page_top    = y+h2;
    the_page->media_box.set_mm(
        the_page_left,
        the_page_bottom,
        the_page_right,
        the_page_top
    );

    if(layer->negative){
        the_contents->push();
            if(dark.use_cmyk){
                the_contents->stroke_colour(dark.C, dark.M, dark.Y, dark.K);
                the_contents->fill_colour  (dark.C, dark.M, dark.Y, dark.K);
            }else{
                the_contents->stroke_colour(dark.R, dark.G, dark.B);
                the_contents->fill_colour  (dark.R, dark.G, dark.B);
            }

            if(dark.A == 1.0){
                the_contents->opaque(opaque);
            }else{
                OpaqueStack* temp_opaque = new OpaqueStack(dark.A, opaque_count);
                temp_opaque->next = opaque_stack;
                opaque_stack      = temp_opaque;
                pdf.add_indirect(temp_opaque->opaque);
                the_page->resources.add_opaque(temp_opaque->opaque);
                the_contents->opaque(temp_opaque->opaque);
            }

            the_contents->rectangle(x-w2-1e6, y-h2-1e6, w+2e6, h+2e6);
            the_contents->fill();
        the_contents->pop();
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

            if(level->count_x > 1 ||
               level->count_y > 1 ){
                level_name.assign(1, 'L');
                level_name.append(to_string(++level_count));
                temp_level_stack        = new LevelForm;
                temp_level_stack->level = new pdf::Form(level_name.c_str(), use_cmyk);
                temp_level_stack->next  = level_stack;
                level_stack             = temp_level_stack;

                level_stack->level->bbox.set(
                    level->left,
                    level->bottom,
                    level->right,
                    level->top
                );

                level_stack->level->resources.add_opaque(opaque);
                apertures.clear();
                int result = render_layer(level_stack->level, level_stack->level, level);
                if(result) return result;

                layer->form->push();

                int x, y;
                for(y = 0; y < level->count_y; y++){
                    for(x = 0; x < level->count_x; x++){
                        layer->form->form(level_stack->level);
                        layer->form->translate(level->step_x, 0.0);
                    }
                    layer->form->translate(
                        level->step_x * -level->count_x,
                        level->step_y);
                }

                layer->form->pop();

                layer->form->resources.add_form(level_stack->level);
                pdf         .add_indirect      (level_stack->level);

                level_stack->level->deflate();
                level_stack->level->update();

            }else{
                layer->form->resources.add_opaque(opaque);
                int result = render_layer(layer->form, layer->form, level);
                if(result) return result;
            }

            level = level->next;
        }
        layer->form->update();
        layer->form->deflate();
        pdf.add_indirect(layer->form);
    }
    the_page->resources.add_form(layer->form);
    the_page->update();
    if(dark.use_cmyk){
        the_contents->stroke_colour(dark.C, dark.M, dark.Y, dark.K);
        the_contents->fill_colour  (dark.C, dark.M, dark.Y, dark.K);
    }else{
        the_contents->stroke_colour(dark.R, dark.G, dark.B);
        the_contents->fill_colour  (dark.R, dark.G, dark.B);
    }

    the_contents->push();
        if(dark.A == 1.0){
            the_contents->opaque(opaque);
        }else{
            OpaqueStack* temp_opaque = new OpaqueStack(dark.A, opaque_count);
            temp_opaque->next = opaque_stack;
            opaque_stack      = temp_opaque;
            pdf.add_indirect(temp_opaque->opaque);
            the_page->resources.add_opaque(temp_opaque->opaque);
            the_contents->opaque(temp_opaque->opaque);
        }

        if(mirror) the_contents->scale(-1, 1);
        the_contents->form(layer->form);
    the_contents->pop();

    convert_strokes_to_fills = false;

    return 0;
}
//------------------------------------------------------------------------------

void Engine::finish(const char* output_file_name){
    Page* this_page;

    double left   =  1e100;
    double bottom =  1e100;
    double right  = -1e100;
    double top    = -1e100;

    // Calculate the extents
    this_page = page;
    while(this_page){
        if(this_page->page->media_box.left  .value < this_page->page->media_box.right.value &&
           this_page->page->media_box.bottom.value < this_page->page->media_box.top  .value ){
            if(left   > this_page->page->media_box.left  .value)
               left   = this_page->page->media_box.left  .value;
            if(bottom > this_page->page->media_box.bottom.value)
               bottom = this_page->page->media_box.bottom.value;
            if(right  < this_page->page->media_box.right .value)
               right  = this_page->page->media_box.right .value;
            if(top    < this_page->page->media_box.top   .value)
               top    = this_page->page->media_box.top   .value;
        }
        this_page = this_page->next;
    }

    this_page = page;
    while(this_page){
        set_media_box(this_page, left, bottom, right, top);
        this_page = this_page->next;
    }

    this_page = page;
    while(this_page){
        if(this_page->contents) this_page->contents->deflate();
        this_page = this_page->next;
    }

    if(page_count){
        pdf.add_indirect(&pages);
        pdf.add_indirect(&outlines);

        pdf.catalogue.set_pages   (&pages);
        pdf.catalogue.set_outlines(&outlines);

        pdf.author.set("gerber2pdf");

        printf("\nInfo: Writing %s\n", output_file_name);
        pdf.write_pdf(output_file_name);

    }else{
        printf("Info: No pages to write\n");
    }
}
//------------------------------------------------------------------------------
