/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "pdf/structs/Rectangle.h"
using namespace pdf::structs;
//------------------------------------------------------------------------------

using std::string;
//------------------------------------------------------------------------------

Rectangle::Rectangle():
    Rectangle(0, 0, 0, 0)
{
}
//------------------------------------------------------------------------------

Rectangle::Rectangle(double width, double height):
    Rectangle(0, 0, width, height)
{
}
//------------------------------------------------------------------------------

Rectangle::Rectangle(double left, double bottom, double right, double top):
    left(left), bottom(bottom), right(right), top(top)
{
    items.push_back(&this->left);
    items.push_back(&this->bottom);
    items.push_back(&this->right);
    items.push_back(&this->top);
}
//------------------------------------------------------------------------------

