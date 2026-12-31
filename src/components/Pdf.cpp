/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "Pdf.h"
//------------------------------------------------------------------------------

#include "toolbox/File.h"
#include "toolbox/FancyPrint.h"

using std::string;
using toolbox::File;
//------------------------------------------------------------------------------

Pdf::Pdf()
{
}
//------------------------------------------------------------------------------

Pdf::~Pdf()
{
}
//------------------------------------------------------------------------------

void Pdf::new_page(const string name)
{
    info("New PDF page: \"%s\"", name.c_str());
}
//------------------------------------------------------------------------------

bool Pdf::write_pdf(const std::string filename)
{
    File file;
    if(!file.open(filename.c_str(), File::Access::Create)){
        error("Cannot open \"%s\" for writing", filename.c_str());
        return false;
    }

    uint64_t file_pointer = 0;
    file_pointer += file.write("%PDF-2.0\n");
    file_pointer += file.write("%\xE2\xE3\xCF\xD3\n");



    return true;
}
//------------------------------------------------------------------------------

