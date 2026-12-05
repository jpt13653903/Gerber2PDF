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

PDF::PDF(){
    first = last = 0;

    info.object = new Dictionary;
    addIndirect(&info);
    addIndirect(&catalogue);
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

void PDF::addIndirect(Indirect* indirect){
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

void PDF::addType1Font(Type1Font* font){
    addIndirect(  font);
    addIndirect(&(font->widths));
    addIndirect(&(font->fontDescriptor));
    addIndirect(&(font->fontDescriptor.fontFile));
}
//------------------------------------------------------------------------------

void PDF::addType3Font(Type3Font* font){
    font->setWidths();
    font->setEncoding();

    addIndirect(  font);
    addIndirect(&(font->widths   ));
    addIndirect(&(font->encoding ));
    addIndirect(&(font->charProcs));
}
//------------------------------------------------------------------------------

static void getXRefEntry(char* buffer, unsigned offset, unsigned gn){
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

void PDF::writePDF(const char* fileName){
    int            bufferLength = 20;
    int            length;
    char*          buffer = new char[20];
    unsigned       filePointer = 0;
    Element*       temp;
    Number      size;
    Number      startRef;
    Dictionary  trailer;
    Dictionary* d = (Dictionary*)info.object;

    d->clear();
    Name type;
    type.set("Info");
    if(!type        .empty()) d->addEntry("Type"        , &type);
    if(!title       .empty()) d->addEntry("Title"       , &title);
    if(!author      .empty()) d->addEntry("Author"      , &author);
    if(!subject     .empty()) d->addEntry("Subject"     , &subject);
    if(!keywords    .empty()) d->addEntry("Keywords"    , &keywords);
    if(!creator     .empty()) d->addEntry("Creator"     , &creator);
    if(!producer    .empty()) d->addEntry("Producer"    , &producer);
    if(!creationDate.empty()) d->addEntry("CreationDate", &creationDate);

    if(last){
        size.value = last->object->reference+1;
    }else{
        size.value = 1;
    }

    if(file.open(fileName, FileWrapper::Access::Create)){
        // Header
        filePointer += file.write("%" PDF_Version "\n", 9);
        filePointer += file.write("%\x85\x9A\xF0\xC7\n", 6);

        // Body
        temp = first;
        while(temp){
            temp->offset = filePointer;
            length = temp->object->getBodyLength();
            if(length > bufferLength){
                delete[] buffer;
                buffer = new char[length];
                bufferLength = length;
            }
            temp->object->getBody(buffer);
            filePointer += file.write(buffer, length);
            temp = temp->next;
        }

        //XRef
        startRef.value = filePointer;
        filePointer += file.write("xref\n", 5);

        Number n;
        n.value = last->object->reference+1;
        filePointer += file.write("0 ", 2);
        length = n.getLength();
        if(length > bufferLength){
            delete[] buffer;
            buffer = new char[length];
            bufferLength = length;
        }
        n.getOutput(buffer);
        filePointer += file.write(buffer, length);
        filePointer += file.write("\n", 1);

        buffer[10] = ' ';
        buffer[16] = ' ';
        buffer[17] = 'f';
        buffer[18] = ' ';
        buffer[19] = '\n';

        getXRefEntry(buffer, 0, 65535);
        filePointer += file.write(buffer, 20);

        buffer[17] = 'n';
        length = 20;
        temp = first;
        while(temp){
            getXRefEntry(buffer, temp->offset, 0);
            filePointer += file.write(buffer, 20);
            temp = temp->next;
        }

        // Trailer________________________________________
                          trailer.addEntry("Size", &size);
                          trailer.addEntry("Root", &catalogue);
        if(d->getCount()) trailer.addEntry("Info", &info);

        filePointer += file.write("trailer\n", 8);
        length = trailer.getLength();
        if(length > bufferLength){
            delete[] buffer;
            buffer = new char[length];
            bufferLength = length;
        }
        trailer.getOutput(buffer);
        filePointer += file.write(buffer, length);
        filePointer += file.write("\nstartxref\n", 11);
        length = startRef.getLength();
        if(length > bufferLength){
            delete[] buffer;
            buffer = new char[length];
            bufferLength = length;
        }
        startRef.getOutput(buffer);
        filePointer += file.write(buffer, length);
        filePointer += file.write("\n%%EOF\n", 7);
        file.close();
    }else{
        error("%s", getErrorString(GetLastError()));
    }

    delete[] buffer;
}
//------------------------------------------------------------------------------
