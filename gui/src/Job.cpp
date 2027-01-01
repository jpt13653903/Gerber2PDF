/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
------------------------------------------------------------------------------*/

#include "Job.h"
//------------------------------------------------------------------------------

#include <QFileInfo>
#include <QRegularExpression>
#include <QSet>

#include "Yaml.h"

using toolbox::Yaml;
//------------------------------------------------------------------------------

const QStringList names::page_sizes   = {"tight", "extents", "A3", "A4", "letter"};
const QStringList names::orientations = {"auto", "portrait", "landscape"};
const QStringList names::textures     = {"fr4", "rogers", "copper", "mask", "silk",
                                         "enig", "hasl", "osp", "silver"};
//------------------------------------------------------------------------------

bool Page::is_shorthand() const
{
    if(layers.size() != 1) return false;

    const PageLayer& layer = layers.front();

    return !layer.named &&
           !layer.colour.is_set() &&
            layer.mirror == PageLayer::Mirror::Inherit &&
            layer.texture.isEmpty() &&
           !lighting && !mirror &&
            page_size.isEmpty() && orientation.isEmpty() &&
           !scale_to_fit.has_value() &&
           !background.is_set();
}
//------------------------------------------------------------------------------

QString Page::display_name() const
{
    if(!name.isEmpty()) return name;
    if(!layers.isEmpty() && !layers.front().source.isEmpty())
        return layers.front().source;
    return "(untitled page)";
}
//------------------------------------------------------------------------------
// Writing
//------------------------------------------------------------------------------

// Quotes a string unless it is safe to write as a plain YAML scalar
static QString scalar(const QString& text)
{
    static const QRegularExpression plain(
        R"(^[A-Za-z0-9_./\\()][A-Za-z0-9 _./\\()+,\-]*$)");
    static const QRegularExpression number(
        R"(^[-+]?(\d|\.\d|\.inf|\.nan))",
        QRegularExpression::CaseInsensitiveOption);
    static const QSet<QString> reserved = {
        "true", "false", "null", "yes", "no", "on", "off", "y", "n"
    };

    bool is_plain = plain.match(text).hasMatch() &&
                   !text.endsWith(' ') &&
                   !number.match(text).hasMatch() &&
                   !reserved.contains(text.toLower());

    if(is_plain) return text;

    QString escaped = text;
    escaped.replace("\\", "\\\\");
    escaped.replace("\"", "\\\"");
    escaped.replace("\n", "\\n");
    escaped.replace("\t", "\\t");
    return "\"" + escaped + "\"";
}
//------------------------------------------------------------------------------

static QString number(double value)
{
    return QString::number(value, 'g', 6);
}
//------------------------------------------------------------------------------

// Returns the key suffix ("" or "_cmyk") and the value of a colour
static QString colour_value(const Colour& colour, QString& suffix)
{
    suffix.clear();

    switch(colour.kind){
        case Colour::Kind::Named:
            return scalar(colour.name);

        case Colour::Kind::Rgb:
        case Colour::Kind::Cmyk:{
            bool   cmyk   = colour.kind == Colour::Kind::Cmyk;
            int    count  = cmyk ? 4 : 3;
            double opaque = cmyk ? 100 : 255;

            if(cmyk) suffix = "_cmyk";

            QStringList parts;
            for(int n = 0; n < count && n < colour.values.size(); n++)
                parts << number(colour.values[n]);

            if(colour.values.size() > count && colour.values[count] != opaque)
                parts << number(colour.values[count]);

            return "[" + parts.join(", ") + "]";
        }

        default:
            return "";
    }
}
//------------------------------------------------------------------------------

static const char* operation_name(MakeStep::Operation operation)
{
    switch(operation){
        case MakeStep::Operation::From:      return "from";
        case MakeStep::Operation::Union:     return "union";
        case MakeStep::Operation::Intersect: return "intersect";
        case MakeStep::Operation::Subtract:  return "subtract";
    }
    return "from";
}
//------------------------------------------------------------------------------

// Writes the keys of one item of a block sequence: the first key gets the dash
class ItemWriter{
    private:
        QString& out;
        QString  first;
        QString  rest;
        bool     is_first = true;

    public:
        ItemWriter(QString& out, int indent):
            out  (out),
            first(QString(indent, ' ') + "- "),
            rest (QString(indent + 2, ' '))
        {
        }

        void key(const QString& name, const QString& value)
        {
            out += (is_first ? first : rest) + name + ": " + value + "\n";
            is_first = false;
        }

        // Starts a nested block (e.g. "layers:"); returns its indentation
        int block(const QString& name)
        {
            out += (is_first ? first : rest) + name + ":\n";
            is_first = false;
            return rest.size() + 2;
        }
};
//------------------------------------------------------------------------------

QString Job::to_yaml() const
{
    QString out;
    out += "# Generated by the Gerber2PDF GUI\n";
    out += "# Reference: docs/schema/job.schema.yaml\n";

    bool first_line = true;
    auto line = [&](const QString& key, const QString& value){
        if(first_line) out += "\n";
        first_line = false;
        out += key + ": " + value + "\n";
    };

    //--- Program and output ---------------------------------------------------

    if( silent_exit)         line("silent_exit", "true");
    if(!warnings)            line("warnings",    "false");
    if(!output.isEmpty())    line("output",      scalar(output));
    if( cmyk)                line("cmyk",        "true");

    //--- Document properties --------------------------------------------------

    if(!title   .isEmpty())  line("title",    scalar(title));
    if(!author  .isEmpty())  line("author",   scalar(author));
    if(!subject .isEmpty())  line("subject",  scalar(subject));
    if(!keywords.isEmpty())  line("keywords", scalar(keywords));

    //--- Bookmarks and page defaults ------------------------------------------

    if(name_is_filename)        line("name_is_filename", "true");
    if(page_size   != "tight")  line("page_size",        page_size);
    if(orientation != "auto")   line("orientation",      orientation);
    if(scale_to_fit)            line("scale_to_fit",     "true");

    if(background.is_set()){
        QString suffix;
        QString value = colour_value(background, suffix);
        line("background" + suffix, value);
    }

    //--- Named layers ---------------------------------------------------------

    if(!layers.isEmpty()){
        out += "\nlayers:\n";
        for(const auto& layer: layers){
            ItemWriter item(out, 2);
            item.key("name", scalar(layer.name));

            int indent = item.block("make");
            for(const auto& step: layer.steps){
                ItemWriter step_item(out, indent);
                step_item.key(operation_name(step.operation), scalar(step.file));
                if(step.fill)     step_item.key("fill",     "true");
                if(step.negative) step_item.key("negative", "true");
            }
        }
    }

    //--- Pages ----------------------------------------------------------------

    out += "\npages:\n";
    for(const auto& page: pages){
        if(page.is_shorthand()){
            const QString& file = page.layers.front().source;
            if(page.name.isEmpty()){
                out += "  - " + scalar(file) + "\n";
            }
            else{
                ItemWriter item(out, 2);
                item.key("name", scalar(page.name));
                item.key("file", scalar(file));
            }
            continue;
        }

        ItemWriter item(out, 2);
        if(!page.name.isEmpty())        item.key("name",        scalar(page.name));
        if( page.lighting)              item.key("lighting",    "true");
        if( page.mirror)                item.key("mirror",      "true");
        if(!page.page_size.isEmpty())   item.key("page_size",   page.page_size);
        if(!page.orientation.isEmpty()) item.key("orientation", page.orientation);
        if( page.scale_to_fit)
            item.key("scale_to_fit", *page.scale_to_fit ? "true" : "false");

        if(page.background.is_set()){
            QString suffix;
            QString value = colour_value(page.background, suffix);
            item.key("background" + suffix, value);
        }

        int indent = item.block("layers");
        for(const auto& layer: page.layers){
            ItemWriter layer_item(out, indent);
            layer_item.key(layer.named ? "layer" : "file", scalar(layer.source));

            if(layer.colour.is_set()){
                QString suffix;
                QString value = colour_value(layer.colour, suffix);
                layer_item.key("colour" + suffix, value);
            }
            if(layer.mirror == PageLayer::Mirror::On)  layer_item.key("mirror", "true");
            if(layer.mirror == PageLayer::Mirror::Off) layer_item.key("mirror", "false");
            if(!layer.texture.isEmpty()) layer_item.key("texture", scalar(layer.texture));
        }
    }
    return out;
}
//------------------------------------------------------------------------------
// Reading
//------------------------------------------------------------------------------

static QString text(const Yaml* value)
{
    if(!value) return "";

    switch(value->type){
        case Yaml::Type::String: return QString::fromStdString(value->string);
        case Yaml::Type::Number: return QString::number(value->number, 'g', 15);
        case Yaml::Type::True:   return "true";
        case Yaml::Type::False:  return "false";
        default:                 return "";
    }
}
//------------------------------------------------------------------------------

static bool boolean(const Yaml* value)
{
    return value && value->type == Yaml::Type::True;
}
//------------------------------------------------------------------------------

static Colour colour(const Yaml* value, bool cmyk)
{
    Colour result;
    if(!value) return result;

    if(value->type == Yaml::Type::String){
        result.kind = Colour::Kind::Named;
        result.name = QString::fromStdString(value->string);
    }
    else if(value->type == Yaml::Type::Array){
        result.kind = cmyk ? Colour::Kind::Cmyk : Colour::Kind::Rgb;
        for(const auto& item: value->items)
            result.values << item->number;

        int    count  = cmyk ? 4 : 3;
        double opaque = cmyk ? 100 : 255;
        while(result.values.size() < count) result.values << 0;
        if(result.values.size() == count)   result.values << opaque;
    }
    return result;
}
//------------------------------------------------------------------------------

static PageLayer::Mirror mirror(const Yaml* value)
{
    return boolean(value) ? PageLayer::Mirror::On : PageLayer::Mirror::Off;
}
//------------------------------------------------------------------------------

bool Job::from_yaml(const QByteArray& source, QString& error, QStringList& ignored)
{
    Yaml data;
    if(!data.parse(source.constData(), source.size())){
        error = "The file is not valid YAML, or uses a YAML feature that "
                "Gerber2PDF does not support (tags, complex keys or "
                "multiple documents).";
        return false;
    }
    if(data.type != Yaml::Type::Object){
        error = "The file does not contain a job: expected a mapping at the top level.";
        return false;
    }

    *this = Job();
    ignored.clear();

    for(const auto& [key, value]: data.objects){
        if     (key == "output")           output           = text(value);
        else if(key == "title")            title            = text(value);
        else if(key == "author")           author           = text(value);
        else if(key == "subject")          subject          = text(value);
        else if(key == "keywords")         keywords         = text(value);
        else if(key == "silent_exit")      silent_exit      = boolean(value);
        else if(key == "warnings")         warnings         = boolean(value);
        else if(key == "cmyk")             cmyk             = boolean(value);
        else if(key == "name_is_filename") name_is_filename = boolean(value);
        else if(key == "page_size")        page_size        = text(value);
        else if(key == "orientation")      orientation      = text(value);
        else if(key == "scale_to_fit")     scale_to_fit     = boolean(value);
        else if(key == "background")       background       = colour(value, false);
        else if(key == "background_cmyk")  background       = colour(value, true);
        else if(key == "colours")          /* anchors only */;
        else if(key == "layers")           /* below */;
        else if(key == "pages")            /* below */;
        else                               ignored << QString::fromStdString(key);
    }

    //--- Named layers ---------------------------------------------------------

    if(const Yaml* list = data["layers"]){
        for(const auto& item: list->items){
            NamedLayer layer;
            layer.name = text((*item)["name"]);

            if(const Yaml* make = (*item)["make"]){
                for(const auto& step_item: make->items){
                    MakeStep step;
                    for(const auto& [key, value]: step_item->objects){
                        if     (key == "from")      { step.operation = MakeStep::Operation::From;      step.file = text(value); }
                        else if(key == "union")     { step.operation = MakeStep::Operation::Union;     step.file = text(value); }
                        else if(key == "intersect") { step.operation = MakeStep::Operation::Intersect; step.file = text(value); }
                        else if(key == "subtract")  { step.operation = MakeStep::Operation::Subtract;  step.file = text(value); }
                        else if(key == "fill")      step.fill     = boolean(value);
                        else if(key == "negative")  step.negative = boolean(value);
                        else ignored << "layers/make/" + QString::fromStdString(key);
                    }
                    layer.steps << step;
                }
            }
            layers << layer;
        }
    }

    //--- Pages ----------------------------------------------------------------

    if(const Yaml* list = data["pages"]){
        for(const auto& item: list->items){
            Page page;

            if(item->type == Yaml::Type::String){
                PageLayer layer;
                layer.source = text(item);
                page.layers << layer;
                pages << page;
                continue;
            }

            for(const auto& [key, value]: item->objects){
                if     (key == "name")            page.name         = text(value);
                else if(key == "lighting")        page.lighting     = boolean(value);
                else if(key == "mirror")          page.mirror       = boolean(value);
                else if(key == "page_size")       page.page_size    = text(value);
                else if(key == "orientation")     page.orientation  = text(value);
                else if(key == "scale_to_fit")    page.scale_to_fit = boolean(value);
                else if(key == "background")      page.background   = colour(value, false);
                else if(key == "background_cmyk") page.background   = colour(value, true);
                else if(key == "file"){
                    PageLayer layer;
                    layer.source = text(value);
                    page.layers << layer;
                }
                else if(key == "layers")          /* below */;
                else ignored << "pages/" + QString::fromStdString(key);
            }

            if(const Yaml* layer_list = (*item)["layers"]){
                for(const auto& layer_item: layer_list->items){
                    PageLayer layer;
                    for(const auto& [key, value]: layer_item->objects){
                        if     (key == "layer")       { layer.named = true;  layer.source = text(value); }
                        else if(key == "file")        { layer.named = false; layer.source = text(value); }
                        else if(key == "colour")      layer.colour  = colour(value, false);
                        else if(key == "colour_cmyk") layer.colour  = colour(value, true);
                        else if(key == "mirror")      layer.mirror  = mirror(value);
                        else if(key == "texture")     layer.texture = text(value);
                        else ignored << "pages/layers/" + QString::fromStdString(key);
                    }
                    page.layers << layer;
                }
            }
            pages << page;
        }
    }

    ignored.removeDuplicates();
    return true;
}
//------------------------------------------------------------------------------
// Helpers
//------------------------------------------------------------------------------

QString Job::output_pdf() const
{
    if(!output.isEmpty()) return output + ".pdf";

    if(!pages.isEmpty() && !pages.back().layers.isEmpty()){
        const PageLayer& layer = pages.back().layers.back();

        if(!layer.named && !layer.source.isEmpty())
            return layer.source + ".pdf";

        for(const auto& named: layers){
            if(named.name == layer.source && !named.steps.isEmpty() &&
               !named.steps.back().file.isEmpty())
                return named.steps.back().file + ".pdf";
        }
    }
    return "Output.pdf";
}
//------------------------------------------------------------------------------

void Job::rebase_paths(const QDir& from, const QDir& to)
{
    auto rebase = [&](QString& path){
        if(path.isEmpty()) return;
        QString absolute = QFileInfo(path).isAbsolute() ? path
                                                        : from.absoluteFilePath(path);
        path = to.relativeFilePath(QDir::cleanPath(absolute));
    };

    rebase(output);

    for(auto& layer: layers)
        for(auto& step: layer.steps) rebase(step.file);

    for(auto& page: pages){
        for(auto& layer: page.layers){
            if(!layer.named) rebase(layer.source);
            if(layer.texture.endsWith(".png", Qt::CaseInsensitive)) rebase(layer.texture);
        }
    }
}
//------------------------------------------------------------------------------

QStringList Job::check() const
{
    QStringList problems;

    if(pages.isEmpty()) problems << "The job has no pages.";

    QSet<QString> layer_names;
    for(const auto& layer: layers){
        if(layer.name.isEmpty())
            problems << "A named layer has no name.";
        else if(layer_names.contains(layer.name))
            problems << QString("The layer name \"%1\" is used more than once.").arg(layer.name);
        layer_names << layer.name;

        if(layer.steps.isEmpty())
            problems << QString("Layer \"%1\" has no steps.").arg(layer.name);

        for(const auto& step: layer.steps){
            if(step.file.isEmpty())
                problems << QString("Layer \"%1\" has a step without a file.").arg(layer.name);
        }
    }

    for(int n = 0; n < pages.size(); n++){
        const Page& page = pages[n];
        QString label = QString("Page %1 (%2)").arg(n + 1).arg(page.display_name());

        if(page.layers.isEmpty())
            problems << label + " has no layers.";

        for(const auto& layer: page.layers){
            if(layer.source.isEmpty())
                problems << label + " has a layer without a file or named layer.";
            else if(layer.named && !layer_names.contains(layer.source))
                problems << label + QString(" uses the unknown layer \"%1\".").arg(layer.source);
        }
    }
    return problems;
}
//------------------------------------------------------------------------------
