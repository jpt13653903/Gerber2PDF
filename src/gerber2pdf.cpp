/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#define DEBUG

#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include "Job.h"
#include "Drill.h"
#include "Gerber.h"
#include "Pdf.h"

#include "toolbox/FancyPrint.h"
#include "toolbox/File.h"
#include "toolbox/Platform.h"
#include "toolbox/Terminal.h"
#include "toolbox/Unicode.h"
#include "toolbox/Yaml.h"
//------------------------------------------------------------------------------

using std::vector;
using std::string;
using std::string_view;

using std::unique_ptr;
using std::make_unique;

using toolbox::File;
using toolbox::Reader;
using toolbox::Yaml;
using toolbox::unicode::to_utf8;
//------------------------------------------------------------------------------

Job job;
Pdf output_pdf;
//------------------------------------------------------------------------------

namespace exit_code{
    static const int Success    = 0;
    static const int Failure    = 1;
    static const int UsageError = 2;
}
//------------------------------------------------------------------------------

static void print_help()
{
    printf(
        "\n"
        "Gerber2PDF, Version %d.%d\n"
        "Built on " __DATE__ " at " __TIME__ "\n"
        "\n"
        "Copyright (C) John-Philip Taylor\n"
        "jpt13653903@gmail.com\n"
        "\n"
        "This program is free software: you can redistribute it and/or modify\n"
        "it under the terms of the GNU General Public License as published by\n"
        "the Free Software Foundation, either version 3 of the License, or\n"
        "(at your option) any later version.\n"
        "\n"
        "This program is distributed in the hope that it will be useful,\n"
        "but WITHOUT ANY WARRANTY; without even the implied warranty of\n"
        "MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the\n"
        "GNU General Public License for more details.\n"
        "\n"
        "You should have received a copy of the GNU General Public License\n"
        "along with this program.  If not, see <http://www.gnu.org/licenses/>\n"
        "\n"
        "Usage:\n"
        "    The version 1 command line parameters are still valid input,\n"
        "    but is now deprecated.  The recommended way of using Gerber2PDF\n"
        "    is a YAML-based job file.\n"
        "\n"
        "    gerber2pdf [file]\n"
        "\n"
        "Examples:\n"
        "    gerber2pdf job.yaml        # Run a job file\n"
        "    gerber2pdf plated.drl      # Convert a Drill file directly\n"
        "    gerber2pdf top_copper.gbr  # Convert a Gerber file directly\n"
        "\n"
        "",
        MAJOR_VERSION, MINOR_VERSION // These are defined in the Makefile
    );
}
//------------------------------------------------------------------------------

static bool get_int(const string& buffer, int& index, int& result)
{
    result = 0;
    while(buffer[index]){
        if(buffer[index] >= '0' && buffer[index] <= '9'){
            result = 10*result + buffer[index] - '0';
        }
        else if(buffer[index] == ','){
            index++;
            return true;
        }
        else{
            return false;
        }
        index++;
    }
    return true;
}
//------------------------------------------------------------------------------

static bool scale_rgb(int R, int G, int B, int A, Job::Colour& result)
{
    if(R < 0 || R > 255) return false;
    if(G < 0 || G > 255) return false;
    if(B < 0 || B > 255) return false;
    if(A < 0 || A > 255) return false;

    result.use_cmyk = false;
    result.R = R/255.0;
    result.G = G/255.0;
    result.B = B/255.0;
    result.A = A/255.0;
    return true;
}
//------------------------------------------------------------------------------

static bool extract_rgb(const string& value, Job::Colour& result)
{
    int i = 0;
    int R, G, B, A;

    if(!get_int(value, i, R)) return false;
    if(!get_int(value, i, G)) return false;
    if(!get_int(value, i, B)) return false;
    if(value[i]){
        if(!get_int(value, i, A)) return false;
    }
    else{
        A = 255;
    }
    return scale_rgb(R, G, B, A, result);
}
//------------------------------------------------------------------------------

static bool get_rgb_const(const string& name, Job::Colour& result)
{
    struct NamedColour{
        const char* name;
        Job::Colour value;
    };
    static const NamedColour colours[] = {
        { "black",         {false, {{0, 0, 0}}, 1}},
        { "white",         {false, {{1, 1, 1}}, 1}},

        { "base_fr4",      {false, {{0.769, 0.698, 0.439}}, 1.0}},
        { "base_rogers",   {false, {{0.871, 0.839, 0.745}}, 1.0}},

        { "copper",        {false, {{0.588, 0.353, 0.196}}, 1.0}},

        { "mask_green",    {false, {{0.063, 0.365, 0.184}}, 0.8}},
        { "mask_purple",   {false, {{0.251, 0.082, 0.478}}, 0.8}},
        { "mask_red",      {false, {{0.667, 0.071, 0.110}}, 0.8}},
        { "mask_yellow",   {false, {{0.910, 0.780, 0.086}}, 0.8}},
        { "mask_blue",     {false, {{0.078, 0.243, 0.675}}, 0.8}},
        { "mask_white",    {false, {{0.976, 0.973, 0.961}}, 0.8}},
        { "mask_black",    {false, {{0.016, 0.016, 0.035}}, 0.8}},

        { "silk_white",    {false, {{0.961, 0.961, 0.941}}, 0.8}},
        { "silk_black",    {false, {{0.078, 0.078, 0.078}}, 0.8}},
        { "silk_yellow",   {false, {{0.941, 0.784, 0.118}}, 0.8}},
        { "silk_red",      {false, {{0.784, 0.118, 0.118}}, 0.8}},
        { "silk_blue",     {false, {{0.118, 0.314, 0.745}}, 0.8}},
        { "silk_green",    {false, {{0.157, 0.588, 0.235}}, 0.8}},
        { "silk_grey",     {false, {{0.549, 0.549, 0.549}}, 0.8}},
        { "silk_metallic", {false, {{0.784, 0.784, 0.804}}, 0.8}},

        { "finish_osp",    {false, {{0.855, 0.541, 0.404}}, 1.0}},
        { "finish_hasl",   {false, {{0.753, 0.753, 0.753}}, 1.0}},
        { "finish_silver", {false, {{0.784, 0.784, 0.804}}, 1.0}},
        { "finish_enig",   {false, {{0.831, 0.686, 0.216}}, 1.0}}
    };
    for(const auto& colour: colours){
        if(name == colour.name){
            result = colour.value;
            return true;
        }
    }
    error("Unknown colour constant \"%s\"", name.c_str());
    return false;
}
//------------------------------------------------------------------------------

static bool extract_rgb(const Yaml& value, Job::Colour& result)
{
    if(value.type == Yaml::Type::String)
        return get_rgb_const(value.string, result);

    int R, G, B, A;

    if(value.items.size() >= 3){
        R = value[0]->number;
        G = value[1]->number;
        B = value[2]->number;
        A = 255;
    }
    else{
        return false;
    }
    if(value.items.size() == 4)
        A = value[3]->number;

    return scale_rgb(R, G, B, A, result);
}
//------------------------------------------------------------------------------

static bool scale_cmyk(int C, int M, int Y, int K, int A, Job::Colour& result)
{
    if(C < 0 || C > 100) return false;
    if(M < 0 || M > 100) return false;
    if(Y < 0 || Y > 100) return false;
    if(K < 0 || K > 100) return false;
    if(A < 0 || A > 100) return false;

    result.use_cmyk = true;
    result.C = C/100.0;
    result.M = M/100.0;
    result.Y = Y/100.0;
    result.K = K/100.0;
    result.A = A/100.0;
    return true;
}
//------------------------------------------------------------------------------

static bool extract_cmyk(const string& value, Job::Colour& result)
{
    int i = 0;
    int C, M, Y, K, A;

    if(!get_int(value, i, C)) return false;
    if(!get_int(value, i, M)) return false;
    if(!get_int(value, i, Y)) return false;
    if(!get_int(value, i, K)) return false;
    if(value[i]){
        if(!get_int(value, i, A)) return false;
    }
    else{
        A = 100;
    }
    return scale_cmyk(C, M, Y, K, A, result);
}
//------------------------------------------------------------------------------

static bool extract_cmyk(const Yaml& value, Job::Colour& result)
{
    if(value.type == Yaml::Type::String)
        return get_rgb_const(value.string, result);

    int C, M, Y, K, A;
    if(value.items.size() >= 4){
        C = value[0]->number;
        M = value[1]->number;
        Y = value[2]->number;
        K = value[3]->number;
        A = 100;
    }
    else{
        return false;
    }
    if(value.items.size() == 5)
        A = value[4]->number;

    return scale_cmyk(C, M, Y, K, A, result);
}
//------------------------------------------------------------------------------

static Job::PageSize extract_page_size(const string& value)
{
    if     (value == "tight"  ) return Job::PageSize::Tight;
    else if(value == "extents") return Job::PageSize::Extents;
    else if(value == "A3"     ) return Job::PageSize::A3;
    else if(value == "A4"     ) return Job::PageSize::A4;
    else if(value == "letter" ) return Job::PageSize::Letter;
    else error("Error: Only \"tight\", \"extents\", \"A3\", \"A4\" and \"letter\" page sizes are supported");
    return Job::PageSize::Default;
}
//------------------------------------------------------------------------------

static Job::Orientation extract_orientation(const string& value)
{
    if     (value == "auto"     ) return Job::Orientation::Auto;
    else if(value == "portrait" ) return Job::Orientation::Portrait;
    else if(value == "landscape") return Job::Orientation::Landscape;
    else error("Error: Only \"auto\", \"portrait\" and \"landscape\" orientations are supported");
    return Job::Orientation::Default;
}
//------------------------------------------------------------------------------

static bool is_absolute(const string& path)
{
    if(path.empty()) return false;
    if(path[0] == '/' || path[0] == '\\') return true; // /x, \x, \\server\x
    if(path.size() > 1 && path[1] == ':') return true; // C:\x
    return false;
}
//------------------------------------------------------------------------------

static string resolve(const string& base, const string& path)
{
    if(base.empty() || is_absolute(path)) return path;
    return base + path;
}
//------------------------------------------------------------------------------

static bool merge_yaml(const string& filename)
{
    string path;
    auto slash = filename.find_last_of("/\\");
    if(slash != string::npos) path = filename.substr(0, slash + 1);

    File file;
    uint64_t filesize;

    unique_ptr<uint8_t[]> buffer(file.read_all(filename.c_str(), &filesize));
    if(!buffer){
        error("Cannot open \"%s\" for reading", filename.c_str());
        return false;
    }

    Yaml data;
    if(!data.parse((const char*)buffer.get())) return false;

    Job::Colour light = {false, {{1, 1, 1}}, 0};
    Job::Colour dark  = {false, {{0, 0, 0}}, 1};

    for(auto& [key, value]: data.objects){
        if(key == "title")
            output_pdf.set_title(value->string);

        else if(key == "author")
            output_pdf.set_author(value->string);

        else if(key == "subject")
            output_pdf.set_subject(value->string);

        else if(key == "keywords")
            output_pdf.set_keywords(value->string);

        else if(key == "silent_exit")
            job.silent_exit = value->type == Yaml::Type::True;

        else if(key == "warnings")
            job.warnings = value->type == Yaml::Type::True;

        else if(key == "output")
            job.output = resolve(path, value->string);

        else if(key == "cmyk")
            job.cmyk = value->type == Yaml::Type::True;

        else if(key == "name_is_filename")
            job.name_is_filename = value->type == Yaml::Type::True;

        else if(key == "page_size")
            job.page_size = extract_page_size(value->string);

        else if(key == "orientation")
            job.orientation = extract_orientation(value->string);

        else if(key == "scale_to_fit")
            job.scale_to_fit = value->type == Yaml::Type::True;

        else if(key == "background"){
            if(!extract_rgb(*value, light)){
                error("Invalid RGB:\n         %s:\n%s", key.c_str(), value->stringify(11).c_str());
                return false;
            }
            light.A = light.A < 0.5 ? 0 : 1;
        }
        else if(key == "background_cmyk"){
            if(!extract_cmyk(*value, light)){
                error("Invalid CMYK:\n         %s:\n%s", key.c_str(), value->stringify(11).c_str());
                return false;
            }
            light.A = light.A < 0.5 ? 0 : 1;
        }
        else if(key == "colours")
            /* ignore */;
        else if(key == "layers")
            /* do later */;
        else if(key == "pages")
            /* do later */;
        else
            warning("Unknown YAML key \"%s\"", key.c_str());
    }
    Yaml* layers = data["layers"];
    if(layers){
        for(auto& layer: layers->items){
            string name;
            if(!(*layer)["name"]){
                error("Layer without a name");
                return false;
            }
            name = (*layer)["name"]->string;

            Yaml* yaml_make_list = (*layer)["make"];
            if(yaml_make_list){
                for(auto& yaml_make_item: yaml_make_list->items){
                    Job::MakeItem make_item;
                    for(auto& [operation, value]: yaml_make_item->objects){
                        if(operation == "from"){
                            make_item.operation = Job::Operation::Normal;
                            make_item.filename  = resolve(path, value->string);
                        }
                        else if(operation == "union"){
                            make_item.operation = Job::Operation::Union;
                            make_item.filename  = resolve(path, value->string);
                        }
                        else if(operation == "intersect"){
                            make_item.operation = Job::Operation::Intersect;
                            make_item.filename  = resolve(path, value->string);
                        }
                        else if(operation == "subtract"){
                            make_item.operation = Job::Operation::Subtract;
                            make_item.filename  = resolve(path, value->string);
                        }
                        else if(operation == "fill")
                            make_item.fill = value->type == Yaml::Type::True;

                        else if(operation == "negative")
                            make_item.negative = value->type == Yaml::Type::True;

                        else
                            warning("Unknown layer operation \"%s\"", operation.c_str());
                    }
                    job.layers[name].push_back(make_item);
                }
            }
        }
    }
    Yaml* pages = data["pages"];
    if(pages){
        for(auto& yaml_page: pages->items){
            Job::Page page;
            page.page_size    = job.page_size;
            page.orientation  = job.orientation;
            page.scale_to_fit = job.scale_to_fit;
            page.background   = light;

            switch(yaml_page->type){
                case Yaml::Type::String:{
                    Job::Layer layer;
                    layer.name   = '<' + yaml_page->string + '>';
                    layer.colour = dark;

                    Job::MakeItem make_item;
                    make_item.filename = resolve(path, yaml_page->string);
                    if(job.layers[layer.name].empty())
                        job.layers[layer.name].push_back(make_item);

                    page.layers.push_back(layer);
                    job.pages.push_back(page);
                    break;
                }
                case Yaml::Type::Object:{
                    for(auto& [key, value]: yaml_page->objects){
                        if(key == "name")
                            page.name = value->string;

                        else if(key == "file"){
                            Job::Layer layer;
                            layer.name   = '<' + value->string + '>';
                            layer.colour = dark;

                            Job::MakeItem make_item;
                            make_item.filename = resolve(path, value->string);
                            if(job.layers[layer.name].empty())
                                job.layers[layer.name].push_back(make_item);

                            page.layers.push_back(layer);
                        }
                        else if(key == "lighting")
                            page.lighting = value->type == Yaml::Type::True;

                        else if(key == "page_size")
                            page.page_size = extract_page_size(value->string);

                        else if(key == "orientation")
                            page.orientation = extract_orientation(value->string);

                        else if(key == "scale_to_fit")
                            page.scale_to_fit = value->type == Yaml::Type::True;

                        else if(key == "background"){
                            if(!extract_rgb(*value, page.background)){
                                error("Invalid RGB:\n         %s:\n%s", key.c_str(), value->stringify(11).c_str());
                                return false;
                            }
                            page.background.A = page.background.A < 0.5 ? 0 : 1;
                        }
                        else if(key == "background_cmyk"){
                            if(!extract_cmyk(*value, page.background)){
                                error("Invalid CMYK:\n         %s:\n%s", key.c_str(), value->stringify(11).c_str());
                                return false;
                            }
                            page.background.A = page.background.A < 0.5 ? 0 : 1;
                        }
                        else if(key == "mirror")
                            page.mirror = value->type == Yaml::Type::True;

                        else if(key == "layers")
                            /* do later */;

                        else
                            warning("Unknown page property \"%s\"", key.c_str());
                    }
                    Yaml* layers = (*yaml_page)["layers"];
                    if(layers){
                        for(auto& yaml_layer: layers->items){
                            Job::Layer layer;
                            layer.colour = dark;
                            layer.mirror = page.mirror;
                            for(auto& [key, value]: yaml_layer->objects){
                                if(key == "layer")
                                    layer.name = value->string;

                                else if(key == "file"){
                                    layer.name = '<' + value->string + '>';
                                    Job::MakeItem make_item;
                                    make_item.filename = resolve(path, value->string);
                                    if(job.layers[layer.name].empty())
                                        job.layers[layer.name].push_back(make_item);
                                }
                                else if(key == "mirror")
                                    layer.mirror = value->type == Yaml::Type::True;

                                else if(key == "colour"){
                                    if(!extract_rgb(*value, layer.colour)){
                                        error("Invalid RGB:\n         %s:\n%s", key.c_str(), value->stringify(11).c_str());
                                        return false;
                                    }
                                }
                                else if(key == "colour_cmyk"){
                                    if(!extract_cmyk(*value, layer.colour)){
                                        error("Invalid CMYK:\n         %s:\n%s", key.c_str(), value->stringify(11).c_str());
                                        return false;
                                    }
                                }
                                else if(key == "texture")
                                    if(value->string.ends_with(".png"))
                                        layer.texture = resolve(path, value->string);
                                    else
                                        layer.texture = value->string;

                                else
                                    warning("Unknown page layer property \"%s\"", key.c_str());
                            }
                            page.layers.push_back(layer);
                        }
                    }
                    job.pages.push_back(page);
                    break;
                }

                default:
                    break;
            }
        }
    }
    return true;
}
//------------------------------------------------------------------------------

static string get_last_filename()
{
    static const string default_name = "Output";

    if(
        job.pages.size() &&
        job.pages.back().layers.size() &&
        job.layers[job.pages.back().layers.back().name].size() &&
        job.layers[job.pages.back().layers.back().name].back().filename.size()
    ){
        return job.layers[job.pages.back().layers.back().name].back().filename;
    }
    return default_name;
}
//------------------------------------------------------------------------------

static bool parse_commandline(vector<string> argv)
{
    Job job_state;

    Job::Colour light = {false, {{1, 1, 1}}, 0};
    Job::Colour dark  = {false, {{0, 0, 0}}, 1};

    Job::PageSize    next_page_size   = Job::PageSize::Default;
    Job::Orientation next_orientation = Job::Orientation::Default;
    bool next_scale_to_fit = false;
    bool next_fill = false;

    bool mirror   = false;
    bool combine  = false;
    bool new_page = true;

    for(auto& arg: argv){
        if(arg[0] == '-'){
            if(arg.starts_with("-job=")){
                if(!merge_yaml(arg.substr(5))) return false;
            }
            else if(arg.starts_with("-output="))
                job.output = arg.substr(8);

            else if(arg.starts_with("-colour=")){
                if(!extract_rgb(arg.substr(8), dark)){
                    error("Invalid RGB: %s", arg.c_str());
                    return false;
                }
            }
            else if(arg.starts_with("-colourCMYK=")){
                if(!extract_cmyk(arg.substr(12), dark)){
                    error("Invalid CMYK: %s", arg.c_str());
                    return false;
                }
            }
            else if(arg.starts_with("-background=")){
                if(!extract_rgb(arg.substr(12), light)){
                    error("Invalid RGB: %s", arg.c_str());
                    return false;
                }
                light.A = light.A < 0.5 ? 0 : 1;
            }
            else if(arg.starts_with("-backgroundCMYK=")){
                if(!extract_cmyk(arg.substr(16), light)){
                    error("Invalid CMYK: %s", arg.c_str());
                    return false;
                }
                light.A = light.A < 0.5 ? 0 : 1;
            }
            else if(arg == "-combine"){
                combine  = true;
                new_page = true;
            }
            else if(arg == "-nocombine")
                combine = false;

            else if(arg == "-mirror")
                mirror = true;

            else if(arg == "-nomirror")
                mirror = false;

            else if(arg == "-nowarnings")
                job.warnings = false;

            else if(arg == "-silentexit")
                job.silent_exit = true;

            else if(arg == "-CMYK")
                job.cmyk = true;

            else if(arg == "-strokes2fills")
                next_fill = true;

            else if(arg == "-name_is_filename")
                job.name_is_filename = true;

            else if(arg.starts_with("-page_size=")){
                job.page_size = extract_page_size(arg.substr(11));
                if(job.page_size == Job::PageSize::Default)
                    job.page_size = Job::PageSize::Tight;
            }
            else if(arg.starts_with("-orientation=")){
                job.orientation = extract_orientation(arg.substr(13));
                if(job.orientation == Job::Orientation::Default)
                    job.orientation = Job::Orientation::Auto;
            }
            else if(arg == "-scale_to_fit")
                job.scale_to_fit = true;

            else if(arg.starts_with("-next_page_size="))
                next_page_size = extract_page_size(arg.substr(16));

            else if(arg.starts_with("-next_orientation="))
                next_orientation = extract_orientation(arg.substr(18));

            else if(arg == "-next_scale_to_fit")
                next_scale_to_fit = true;

            else{
                error("Unknown command-line parameter: %s", arg.c_str());
                return false;
            }
            continue; // handle the next argument
        }

        if(arg.size() > 1){
            if(arg.ends_with(".yaml")){
                if(!merge_yaml(arg)) return false;
            }
            else{
                Job::Layer layer;
                layer.name   = '<' + arg + '>';
                layer.mirror = mirror;
                layer.colour = dark;

                if(next_fill) layer.name += " (filled)";

                Job::MakeItem make_item;
                make_item.filename = arg;
                make_item.fill     = next_fill;
                next_fill          = false;
                if(job.layers[layer.name].empty())
                    job.layers[layer.name].push_back(make_item);

                if(new_page || !combine){
                    Job::Page page;
                    new_page = false;

                    if(next_page_size == Job::PageSize::Default)
                        page.page_size = job.page_size;
                    else
                        page.page_size = next_page_size;
                    next_page_size = Job::PageSize::Default;

                    if(next_orientation == Job::Orientation::Default)
                        page.orientation = job.orientation;
                    else
                        page.orientation = next_orientation;
                    next_orientation = Job::Orientation::Default;

                    if(next_scale_to_fit)
                        page.scale_to_fit = true;
                    else
                        page.scale_to_fit = job.scale_to_fit;
                    next_scale_to_fit = false;

                    page.background = light;

                    page.mirror = mirror;

                    page.layers.push_back(layer);
                    job.pages.push_back(page);
                }
                else{
                    job.pages.back().layers.push_back(layer);
                }
            }
        }
    }

    if(job.output.empty()){
        job.output = get_last_filename();
    }
    job.output.append(".pdf");

    return true;
}
//------------------------------------------------------------------------------

#ifdef WINVER
    static bool parse_commandline(int argc, const wchar_t** wargv)
    {
        vector<string> argv_string;
        argv_string.reserve(argc);
        for(int n = 1; n < argc; n++){
            argv_string.push_back(to_utf8((const char16_t*)wargv[n]));
        }
        return parse_commandline(argv_string);
    }
#endif
//------------------------------------------------------------------------------

#ifdef NIX
    static bool parse_commandline(int argc, const char** argv)
    {
        vector<string> argv_string;
        argv_string.reserve(argc);
        for(int n = 1; n < argc; n++){
            argv_string.push_back(argv[n]);
        }
        return parse_commandline(argv_string);
    }
#endif
//------------------------------------------------------------------------------

enum class FileType{ Unknown, Drill, Gerber };
static FileType get_file_type(const uint8_t* buffer)
{
    Reader reader("Source", (const char*)buffer);
    while(!reader.at_end()){
        string line = reader.get_line();
        if(line.starts_with(";"     )) return FileType::Drill;
        if(line.starts_with("M48"   )) return FileType::Drill;
        if(line.starts_with("METRIC")) return FileType::Drill;
        if(line.starts_with("INCH"  )) return FileType::Drill;
        if(line.starts_with("T"     )) return FileType::Drill;
        if(line.starts_with("M30"   )) return FileType::Drill;

        if(line.starts_with("%FS"   )) return FileType::Gerber;
        if(line.starts_with("%MO"   )) return FileType::Gerber;
        if(line.starts_with("%AD"   )) return FileType::Gerber;
        if(line.starts_with("%LP"   )) return FileType::Gerber;
        if(line.ends_with  ("*%"    )) return FileType::Gerber;
        if(line.ends_with  ("*"     )) return FileType::Gerber;
    }
    return FileType::Unknown;
}
//------------------------------------------------------------------------------

static bool parse_drill(const string& name, const uint8_t* buffer)
{
    info("Parsing Drill file \"%s\"", name.c_str());
    auto drill = make_unique<Drill>(buffer);

    if(!drill->parse()) return false;

    job.files[name] = std::move(drill);
    return true;
}
//------------------------------------------------------------------------------

static bool parse_gerber(const string& name, const uint8_t* buffer)
{
    info("Parsing Gerber file \"%s\"", name.c_str());
    auto gerber = make_unique<Gerber>(job.warnings, buffer);

    if(!gerber->parse()) return false;

    job.files[name] = std::move(gerber);
    return true;
}
//------------------------------------------------------------------------------

static bool parse_files()
{
    for(auto& [name, list]: job.layers){
        for(auto& item: list){
            if(item.filename.empty()){
                error("Empty filename in layer \"%s\"", name.c_str());
                return false;
            }
            if(job.files.contains(item.filename))
                continue;

            File file;
            unique_ptr<uint8_t[]> buffer(file.read_all(item.filename.c_str()));
            if(!buffer){
                error("Cannot read \"%s\"", item.filename.c_str());
                return false;
            }
            switch(get_file_type(buffer.get())){
                case FileType::Drill:
                    if(!parse_drill(item.filename, buffer.get())) return false;
                    break;

                case FileType::Gerber:
                    if(!parse_gerber(item.filename, buffer.get())) return false;
                    break;

                default:
                    error("Cannot determine file type of \"%s\"", item.filename.c_str());
                    return false;
            }
        }
    }
    return true;
}
//------------------------------------------------------------------------------

static string get_layer_name(const string& key)
{
    if(key.starts_with('<') && key.find('>') != string::npos){
        string filename = key.substr(1, key.find('>') - 1);
        if(job.name_is_filename){
            return filename;
        }
        auto& list = job.layers[key];
        if(list.empty()){
            return "Empty";
        }
        auto& make_item = list.front();
        auto& source = job.files[make_item.filename];
        if(!source->image.name.empty())
            return source->image.name;
        else
            return filename;
    }
    else{
        return key;
    }
}
//------------------------------------------------------------------------------

static string get_page_name(Job::Page& page)
{
    if(!page.name.empty()){
        return page.name;
    }
    if(page.layers.empty()){
        return "Empty";
    }
    auto& layer = page.layers.front();
    if(layer.name.empty() || !job.layers.contains(layer.name)){
        return "Empty";
    }
    return get_layer_name(layer.name);
}
//------------------------------------------------------------------------------

#include "pdf/graphics/TilingPattern.h"
#include "pdf/graphics/Contents.h"

static bool generate_pdf()
{
    pdf::graphics::TilingPattern the_pattern(2 * (72.0/25.4));
    the_pattern.make_checkerboard();
    auto& pattern = output_pdf.new_indirect(the_pattern);

    pdf::graphics::Contents the_contents;
    auto& contents = output_pdf.new_indirect(the_contents);
    the_contents.make_mm();

    the_contents.push();
        the_contents.use_pattern("BGP");
        the_contents.rectangle(0, 0, 1000, 1000);
        the_contents.fill();
    the_contents.pop();

    the_contents.stroke_colour(1, 0, 0);
    the_contents.fill_colour(0, 1, 0);
    the_contents.ellipse(20, 20, 5, 20);
    the_contents.circle(100, 100, 5);
    the_contents.fill_stroke();

    for(auto& [name, _]: job.layers){
        output_pdf.new_optional(get_layer_name(name));
    }
    for(auto& page: job.pages){
        auto& the_page = output_pdf.new_page(get_page_name(page));
        the_page.resources.add_pattern("BGP", pattern);
        the_page.set_contents(contents);
    }
    output_pdf.write_pdf(job.output);
    return true;
}
//------------------------------------------------------------------------------

static int pause_exit(int code)
{
    if(!job.silent_exit) toolbox::pause();
    return code;
}
//------------------------------------------------------------------------------

#ifdef WINVER
    int wmain(int argc, const wchar_t** argv)
#else
    int main(int argc, const char** argv)
#endif
{
    toolbox::setup_terminal();

    if(argc < 2){
        print_help();
        toolbox::pause();
        return exit_code::Success;
    }

    if(!parse_commandline(argc, argv)) return pause_exit(exit_code::UsageError);
    debug("Job Description:\n\n%s\n", job.stringify().c_str());

    if(!parse_files ()) return pause_exit(exit_code::Failure);
    if(!generate_pdf()) return pause_exit(exit_code::Failure);

    return pause_exit(exit_code::Success);
}
//------------------------------------------------------------------------------

