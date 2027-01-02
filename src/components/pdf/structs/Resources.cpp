/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "pdf/structs/Resources.h"
using namespace pdf::structs;
//------------------------------------------------------------------------------

using std::string;
//------------------------------------------------------------------------------

Resources::Resources()
{
    graphics_state.oneline = true;
    colour_space  .oneline = true;
    pattern       .oneline = true;
    shading       .oneline = true;
    x_object      .oneline = true;
    font          .oneline = true;
    properties    .oneline = true;
}
//------------------------------------------------------------------------------

void Resources::add_graphics_state(const string& name, const objects::Indirect& object)
{
    graphics_state[name] = &object;
    (*this)["ExtGState"] = &graphics_state;
}
//------------------------------------------------------------------------------

void Resources::add_colour_space(const string& name, const objects::Indirect& object)
{
    colour_space[name] = &object;
    (*this)["ColourSpace"] = &colour_space;
}
//------------------------------------------------------------------------------

void Resources::add_pattern(const string& name, const objects::Indirect& object)
{
    pattern[name] = &object;
    (*this)["Pattern"] = &pattern;
}
//------------------------------------------------------------------------------

void Resources::add_shading(const string& name, const objects::Indirect& object)
{
    shading[name] = &object;
    (*this)["Shading"] = &shading;
}
//------------------------------------------------------------------------------

void Resources::add_x_object(const string& name, const objects::Indirect& object)
{
    x_object[name] = &object;
    (*this)["XObject"] = &x_object;
}
//------------------------------------------------------------------------------

void Resources::add_font(const string& name, const objects::Indirect& object)
{
    font[name] = &object;
    (*this)["Font"] = &font;
}
//------------------------------------------------------------------------------

void Resources::add_proc_set(const string& name, const objects::Indirect& object)
{
    proc_set.items.push_back(&object);
    (*this)["ProcSet"] = &proc_set;
}
//------------------------------------------------------------------------------

void Resources::add_properties(const string& name, const objects::Indirect& object)
{
    properties[name] = &object;
    (*this)["Properties"] = &properties;
}
//------------------------------------------------------------------------------

