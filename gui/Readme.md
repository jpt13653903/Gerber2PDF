# Gerber2PDF GUI

A graphical front end for Gerber2PDF.  It builds a job file (`job.yaml`)
and then runs the `gerber2pdf` command-line program to generate the PDF.  The
GUI is a separate program: it doesn't link with the converter, and the
converter doesn't depend on Qt.

The job file format is described in the
[user guide](../docs/user_guide/Readme.md) and the
[schema](../docs/schema/job.schema.yaml).

--------------------------------------------------------------------------------

## Requirements

- **Qt 6.5 or later**, with the *Qt Widgets* module.
  The *Qt PDF* module is optional.  With it the GUI shows a built-in preview;
  without it, use *Build* &rarr; *Open PDF in viewer* instead.
- **CMake 3.21 or later**, and preferably **Ninja**.
- **A C++20 compiler**: MinGW-w64 or MSVC on Windows, GCC or Clang elsewhere.
- **The toolbox submodule**, because the GUI reads job files with the same YAML
  parser as the converter:

  ```sh
  git submodule update --init --recursive
  ```

- **The `gerber2pdf` command-line program**, built with `make` in the
  repository root.  See [Running](#running) for how the GUI finds it.

--------------------------------------------------------------------------------

## Building

All the commands below are run from the repository root.

### Windows

Also available indirectly with winget:

```
winget install miurahr.aqtinstall

aqt install-qt  windows desktop 6.8.3 win64_mingw -m qtpdf -O C:\Qt
aqt install-tool windows desktop tools_mingw1310 -O C:\Qt
```

Build with:

```
cmake -S gui -B gui/build -G Ninja -DCMAKE_BUILD_TYPE=Release `
      -DCMAKE_PREFIX_PATH=C:\Qt\6.8.3\mingw_64 `
      -DCMAKE_CXX_COMPILER=C:/Qt/Tools/mingw1310_64/bin/g++.exe
cmake --build gui/build
```

1. Install Qt with the [Qt Online Installer](https://www.qt.io/download-qt-installer).
   Under *Qt* &rarr; *Qt 6.x*, select:
   - **MinGW 64-bit** (or an MSVC build, if you use Visual Studio)
   - **Qt PDF**, under *Additional Libraries*, for the preview

   Under *Build Tools*, select the **MinGW** toolchain that matches, **CMake**
   and **Ninja**.
2. Open a terminal with Qt's tools on the `PATH`.  The *Qt 6.x (MinGW)* shortcut
   in the Start menu does this.  Or add them yourself, adjusting the versions:

   ```bat
   set PATH=C:\Qt\6.8.3\mingw_64\bin;C:\Qt\Tools\mingw1310_64\bin;C:\Qt\Tools\Ninja;C:\Qt\Tools\CMake_64\bin;%PATH%
   ```

3. Configure and build:

   ```bat
   cmake -S gui -B gui/build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH=C:\Qt\6.8.3\mingw_64
   cmake --build gui/build
   ```

The program is `gui\build\gerber2pdf_gui.exe`.

Use the MinGW toolchain that came with Qt.  A different MinGW build (TDM-GCC,
for example) may not be binary-compatible with Qt's libraries.

### Linux

Install Qt 6 and the build tools from your distribution.  On Debian or Ubuntu:

```sh
sudo apt install build-essential cmake ninja-build qt6-base-dev qt6-pdf-dev
```

Leave out `qt6-pdf-dev` if your distribution doesn't have it; the GUI then
builds without the preview.  Then:

```sh
cmake -S gui -B gui/build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build gui/build
```

The program is `gui/build/gerber2pdf_gui`.

### macOS

```sh
brew install qt cmake ninja
cmake -S gui -B gui/build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH="$(brew --prefix qt)"
cmake --build gui/build
```

The program is `gui/build/gerber2pdf_gui.app`.

### Qt Creator

Open `gui/CMakeLists.txt` with *File* &rarr; *Open File or Project*, choose a
Qt 6 kit, and build.

### Checking for the preview

CMake reports whether it found Qt PDF while it configures:

```
-- Qt PDF found: the built-in preview is enabled
```

--------------------------------------------------------------------------------

## Running

Start `gerber2pdf_gui`, optionally with a job file to open:

```sh
gui/build/gerber2pdf_gui docs/examples/USB\ PIC/job.yaml
```

On Windows, when run from outside the Qt terminal, the program needs Qt's
DLLs.  Either put Qt's `bin` folder on the `PATH`, or copy the DLLs next to
the program once:

```bat
windeployqt gui\build\gerber2pdf_gui.exe
```

### Finding `gerber2pdf`

When it generates a PDF, the GUI looks for the command-line program in this
order:

1. The location chosen with *Build* &rarr; *Locate gerber2pdf*, which is
   remembered.
2. Next to the GUI program.
3. The repository's `bin` folder, where `make` puts it, if the GUI runs from
   `gui/build`.
4. The `PATH`.

If none of these work, the GUI asks you to locate it.

### Using the GUI

The window has three panes:

- **The tree, on the left**, holds the document settings, the named layers and
  the pages.  Each page's layers are listed from the bottom up, each with a
  swatch of its colour.
- **The editor, in the middle**, changes whatever is selected in the tree.
- **The tabs, on the right**, show the preview, the `job.yaml` the GUI will
  write, and the log from the last run of `gerber2pdf`.

A typical session:

1. *Edit* &rarr; *Add pages from files* adds one page per Gerber or drill file.
2. *Add layer to page* puts more files on a page.  Give each layer a colour,
   and *Move up* or *Move down* to change the stacking order.
3. For realistic rendering, *Add named layer* to combine files, e.g. a filled
   board outline with the drill holes subtracted.  Then use it on a page by
   setting the layer's *Source* to *Named layer*.
4. *Build* &rarr; *Generate PDF* (<kbd>F5</kbd>) saves the job file, runs
   `gerber2pdf` in the job file's folder, and shows the result.

File names are saved relative to the job file.  When you save a job under a
new name, the GUI rewrites the relative paths so that they still point at the
same files.

| Shortcut                       | Action |
| :--                            | :--    |
| <kbd>Ctrl</kbd>+<kbd>N</kbd>   | New job |
| <kbd>Ctrl</kbd>+<kbd>O</kbd>   | Open a job file |
| <kbd>Ctrl</kbd>+<kbd>S</kbd>   | Save |
| <kbd>F5</kbd>                  | Save and generate the PDF |
| <kbd>Delete</kbd>              | Remove the selected item (while the tree has focus) |
| <kbd>Ctrl</kbd>+<kbd>Up</kbd>/<kbd>Down</kbd> | Move the selected item (while the tree has focus) |

Right-click in the tree for the same editing commands.

### Limitations

- **Comments and anchors are not kept.**  The GUI writes the job file from its
  own model, so comments, the `colours` list and YAML anchors are lost.
  Colours that used aliases are written out as values.  The GUI warns before
  it overwrites a file that had comments or anchors.
- **Unknown keys are dropped.**  Keys the GUI doesn't know are listed in the
  *Log* tab when the file opens, and are not saved.
- **Built-in colours are duplicated.**  The swatches for built-in colours come
  from a copy of the table in `src/gerber2pdf.cpp`.  If that table changes,
  update `gui/src/ColourEdit.cpp` to match.

--------------------------------------------------------------------------------

## Packaging

Qt's deployment tools copy the libraries the program needs next to it:

| Platform | Command |
| :--      | :--     |
| Windows  | `windeployqt --release gerber2pdf_gui.exe` |
| macOS    | `macdeployqt gerber2pdf_gui.app -dmg` |
| Linux    | [linuxdeploy](https://github.com/linuxdeploy/linuxdeploy) with its Qt plugin, to build an AppImage |

Put `gerber2pdf` (or `gerber2pdf.exe`) in the same folder, so that the GUI
finds it without any set-up.

--------------------------------------------------------------------------------

## Source layout

| File | Contents |
| :--  | :--      |
| `src/Job.*`        | The job model, which mirrors the schema, with YAML reading and writing |
| `src/ColourEdit.*` | The colour picker: default, built-in name, RGB(A) or CMYK(A) |
| `src/Editors.*`    | The property editors for the document, named layers, pages and page layers |
| `src/MainWindow.*` | The window, the tree, the menus, running `gerber2pdf` and the preview |
| `src/main.cpp`     | Start-up |
