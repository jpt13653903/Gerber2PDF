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

#include "PDF.h"
using namespace pdf;
//------------------------------------------------------------------------------

#include "pdf/Dictionary.h"
#include "pdf/Name.h"
#include "pdf/Number.h"

#include "toolbox/FancyPrint.h"
//------------------------------------------------------------------------------

static const char* PDF_Version = "PDF-2.0";
//------------------------------------------------------------------------------

PDF::PDF(){
    first = last = 0;

    info.object = new Dictionary;
    add_indirect(&info);
    add_indirect(&catalogue);
}
//------------------------------------------------------------------------------

PDF::~PDF(){
    delete info.object;

    while(first){
        last  = first;
        first = first->next;
        delete last;
    }
}
//------------------------------------------------------------------------------

void PDF::add_indirect(Indirect* indirect){
    Element* temp = new Element;

    temp->object = indirect;
    temp->next   = 0;

    if(first){
        temp->object->reference = last->object->reference+1;
        last->next = temp;
    }else{
        temp->object->reference = 1;
        first = temp;
    }
    last = temp;
}
//------------------------------------------------------------------------------

void PDF::add_type1_font(Type1Font* font){
    add_indirect(  font);
    add_indirect(&(font->widths));
    add_indirect(&(font->font_descriptor));
    add_indirect(&(font->font_descriptor.font_file));
}
//------------------------------------------------------------------------------

void PDF::add_type3_font(Type3Font* font){
    font->set_widths();
    font->set_encoding();

    add_indirect(  font);
    add_indirect(&(font->widths   ));
    add_indirect(&(font->encoding ));
    add_indirect(&(font->char_procs));
}
//------------------------------------------------------------------------------

static void get_x_ref_entry(char* buffer, unsigned offset, unsigned gn){
    int j;
    for(j = 9; j >= 0; j--){
        buffer[j] = (offset % 10) + '0';
        offset   /= 10;
    }
    for(j = 15; j >= 11; j--){
        buffer[j] = (gn % 10) + '0';
        gn       /= 10;
    }
}
//------------------------------------------------------------------------------

void PDF::write_pdf(const char* file_name){
    int            buffer_length = 20;
    int            length;
    char*          buffer = new char[20];
    unsigned       file_pointer = 0;
    Element*       temp;
    Number      size;
    Number      start_ref;
    Dictionary  trailer;
    Dictionary* d = (Dictionary*)info.object;

    d->clear();
    Name type;
    type.set("Info");
    if(!type        .empty()) d->add_entry("Type"        , &type);
    if(!title       .empty()) d->add_entry("Title"       , &title);
    if(!author      .empty()) d->add_entry("Author"      , &author);
    if(!subject     .empty()) d->add_entry("Subject"     , &subject);
    if(!keywords    .empty()) d->add_entry("Keywords"    , &keywords);
    if(!creator     .empty()) d->add_entry("Creator"     , &creator);
    if(!producer    .empty()) d->add_entry("Producer"    , &producer);
    if(!creation_date.empty()) d->add_entry("CreationDate", &creation_date);

    if(last){
        size.value = last->object->reference+1;
    }else{
        size.value = 1;
    }

    if(file.open(file_name, toolbox::FileWrapper::Access::Create)){
        // Header
        char buf[0x10];
        snprintf(buf, 0x10, "%%%s\n", PDF_Version);
        file_pointer += file.write(buf, strlen(buf));
        file_pointer += file.write("%\x85\x9A\xF0\xC7\n", 6);

        // Body
        temp = first;
        while(temp){
            temp->offset = file_pointer;
            length = temp->object->get_body_length();
            if(length > buffer_length){
                delete[] buffer;
                buffer = new char[length];
                buffer_length = length;
            }
            temp->object->get_body(buffer);
            file_pointer += file.write(buffer, length);
            temp = temp->next;
        }

        //XRef
        start_ref.value = file_pointer;
        file_pointer += file.write("xref\n", 5);

        Number n;
        n.value = last->object->reference+1;
        file_pointer += file.write("0 ", 2);
        length = n.get_length();
        if(length > buffer_length){
            delete[] buffer;
            buffer = new char[length];
            buffer_length = length;
        }
        n.get_output(buffer);
        file_pointer += file.write(buffer, length);
        file_pointer += file.write("\n", 1);

        buffer[10] = ' ';
        buffer[16] = ' ';
        buffer[17] = 'f';
        buffer[18] = ' ';
        buffer[19] = '\n';

        get_x_ref_entry(buffer, 0, 65535);
        file_pointer += file.write(buffer, 20);

        buffer[17] = 'n';
        length = 20;
        temp = first;
        while(temp){
            get_x_ref_entry(buffer, temp->offset, 0);
            file_pointer += file.write(buffer, 20);
            temp = temp->next;
        }

        // Trailer________________________________________
                          trailer.add_entry("Size", &size);
                          trailer.add_entry("Root", &catalogue);
        if(d->get_count()) trailer.add_entry("Info", &info);

        file_pointer += file.write("trailer\n", 8);
        length = trailer.get_length();
        if(length > buffer_length){
            delete[] buffer;
            buffer = new char[length];
            buffer_length = length;
        }
        trailer.get_output(buffer);
        file_pointer += file.write(buffer, length);
        file_pointer += file.write("\nstartxref\n", 11);
        length = start_ref.get_length();
        if(length > buffer_length){
            delete[] buffer;
            buffer = new char[length];
            buffer_length = length;
        }
        start_ref.get_output(buffer);
        file_pointer += file.write(buffer, length);
        file_pointer += file.write("\n%%EOF\n", 7);
        file.close();
    }else{
        error("%s", toolbox::get_error_string(GetLastError()));
    }

    delete[] buffer;
}
//------------------------------------------------------------------------------
