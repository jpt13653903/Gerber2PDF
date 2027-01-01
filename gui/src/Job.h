/*------------------------------------------------------------------------------

SPDX-FileCopyrightText: John-Philip Taylor <jpt13653903@gmail.com>
SPDX-License-Identifier: GPL-3.0-or-later
--------------------------------------------------------------------------------

In-memory model of a job file.  It mirrors docs/schema/job.schema.yaml, so that
saving is a matter of writing this structure out as YAML.
------------------------------------------------------------------------------*/

#ifndef Job_h
#define Job_h
//------------------------------------------------------------------------------

#include <optional>

#include <QDir>
#include <QList>
#include <QString>
#include <QStringList>
//------------------------------------------------------------------------------

struct Colour{
    enum class Kind{ None, Named, Rgb, Cmyk };

    Kind          kind = Kind::None;
    QString       name;   // Kind::Named
    QList<double> values; // Kind::Rgb:  R, G, B, A in 0..255
                          // Kind::Cmyk: C, M, Y, K, A in 0..100

    bool is_set() const { return kind != Kind::None; }
};
//------------------------------------------------------------------------------

struct MakeStep{
    enum class Operation{ From, Union, Intersect, Subtract };

    Operation operation = Operation::From;
    QString   file;
    bool      fill      = false;
    bool      negative  = false;
};
//------------------------------------------------------------------------------

struct NamedLayer{
    QString         name;
    QList<MakeStep> steps;
};
//------------------------------------------------------------------------------

struct PageLayer{
    enum class Mirror{ Inherit, On, Off };

    bool    named  = false; // true: "source" is a named layer; false: a file
    QString source;
    Colour  colour;
    Mirror  mirror = Mirror::Inherit;
    QString texture;        // empty, a built-in name or a .png file
};
//------------------------------------------------------------------------------

struct Page{
    QString             name;
    bool                lighting = false;
    bool                mirror   = false;
    QString             page_size;   // empty: use the global value
    QString             orientation; // empty: use the global value
    std::optional<bool> scale_to_fit;
    Colour              background;  // Kind::None: use the global value
    QList<PageLayer>    layers;

    // True if the page can be written as "- file.grb" or "{name, file}"
    bool is_shorthand() const;

    // The name shown in the tree: the page name, or the first layer's source
    QString display_name() const;
};
//------------------------------------------------------------------------------

struct Job{
    QString output;
    QString title;
    QString author;
    QString subject;
    QString keywords;

    bool silent_exit      = false;
    bool warnings         = true;
    bool cmyk             = false;
    bool name_is_filename = false;

    QString page_size    = "tight";
    QString orientation  = "auto";
    bool    scale_to_fit = false;
    Colour  background;

    QList<NamedLayer> layers;
    QList<Page>       pages;
    //--------------------------------------------------------------------------

    QString to_yaml() const;

    // Replaces the contents of this job.  Keys that the GUI does not know are
    // listed in "ignored".
    bool from_yaml(const QByteArray& text, QString& error, QStringList& ignored);

    // The PDF the CLI will write, relative to the job file, following the same
    // rule as the CLI: "output", else the last file of the last page.
    QString output_pdf() const;

    // Rewrites every relative path so that it stays correct when the job file
    // moves from "from" to "to".  Absolute paths become relative where possible.
    void rebase_paths(const QDir& from, const QDir& to);

    // Problems that would stop the CLI from producing the expected output
    QStringList check() const;
};
//------------------------------------------------------------------------------

namespace names{
    extern const QStringList page_sizes;
    extern const QStringList orientations;
    extern const QStringList textures;
}
//------------------------------------------------------------------------------

#endif
//------------------------------------------------------------------------------
