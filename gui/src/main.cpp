/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include <QApplication>

#include "MainWindow.h"
//------------------------------------------------------------------------------

int main(int argc, char** argv)
{
    QApplication application(argc, argv);
    application.setOrganizationName("Gerber2PDF");
    application.setApplicationName  ("Gerber2PDF GUI");
    application.setApplicationVersion(GUI_VERSION);

    MainWindow window;
    window.show();

    // gerber2pdf_gui [job.yaml]
    QStringList arguments = application.arguments();
    if(arguments.size() > 1) window.open(arguments[1]);

    return application.exec();
}
//------------------------------------------------------------------------------
