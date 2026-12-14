//==============================================================================
// Copyright (C) John-Philip Taylor
// jpt13653903@gmail.com
//
// This file is part of Gerber2PDF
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

#include "Engine.h"

#include "toolbox/Platform.h"
#include "toolbox/Terminal.h"
#include "toolbox/Unicode.h"

#include "gerber/Globals.h"
//------------------------------------------------------------------------------

bool silent_exit = false;
//------------------------------------------------------------------------------

static int pauseOnExit(){
    if(silent_exit) return 0;
    printf("\nPress Enter to continue\n");
    char c;
    return scanf("%c", &c);
}
//------------------------------------------------------------------------------

static bool get_int(const char* buffer, int* index, int* result){
    *result = 0;
    while(buffer[*index]){
        if(buffer[*index] >= '0' && buffer[*index] <= '9'){
            *result = 10*(*result) + buffer[*index] - '0';

        }else if(buffer[*index] == ','){
            (*index)++;
            return true;

        }else{
            return false;
        }
        (*index)++;
    }
    return true;
}
//------------------------------------------------------------------------------

static bool string_start(const char* string, const char* start){
    int j;
    for(j = 0; string[j] && start[j]; j++){
        if(string[j] != start[j]) return false;
    }
    return !start[j];
}
//------------------------------------------------------------------------------

#ifdef NIX
    static unsigned long GetCurrentDirectory(
        unsigned long buffer_length,
        char*         buffer
    ){
        if(!getcwd(buffer, buffer_length)) return 0;
        return strlen(buffer);
    }
#endif
//------------------------------------------------------------------------------

#ifdef WINVER
    int wmain(int argc, const wchar_t** wargv){
        if(argc > 0x1000) argc = 0x1000;
        std::string argv_string[0x1000];
        const char* argv[0x1000];
        for(int n = 0; n < argc; n++){
            argv_string[n] = toolbox::unicode::to_utf8((const char16_t*)wargv[n]);
            argv       [n] = argv_string[n].c_str();
        }
#else
    int main(int argc, const char** argv){
#endif

    toolbox::setup_terminal();

    Engine engine;

    int j;
    int result;

    std::string output_file_name;
    std::string file_name;

    int arg;

    if(argc < 2){
        printf(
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
            "Usage: Gerber2PDF [-silentexit] [-nowarnings] [-CMYK] ...\n"
            "       [-output=output_file_name] ...\n"
            "       [-background=R,G,B[,A]] [-backgroundCMYK=C,M,Y,K[,A]] ...\n"
            "       [-strokes2fills] [-name_is_filename] ...\n"
            "       [-page_size=extents|A3|A4|letter] ...\n"
            "       [-orientation=portrait|landscape] [-scale_to_fit] ...\n"
            "       [-next_page_size=extents|A3|A4|letter] ...\n"
            "       [-next_orientation=portrait|landscape] [-next_scale_to_fit] ...\n"
            "       file_1 [-combine] file_2 file_3 file_4...\n"
            "       [-colour=R,G,B[,A]] [-colourCMYK=C,M,Y,K[,A]] [-mirror] ...\n"
            "       [-nomirror] [-nocombine] ... file_N\n"
            "\n"
            "Example: Gerber2PDF -output=My_Project\n"
            "         top_silk.grb bottom_silk.grb\n"
            "         top_copper.grb inner_copper_1.grb\n"
            "         inner_copper_2.grb bottom_copper.grb\n"
            "         bottom_solder_mask.grb top_solder_mask.grb\n"
            "         board_outline.grb\n"
            "         -combine -mirror\n"
            "         -colour=255,0,0     bottom_copper.grb\n"
            "         -colour=0,128,0,200 bottom_solder_mask.grb\n"
            "         -colour=0,0,255     board_outline.grb\n"
            "         -combine -nomirror\n"
            "         -colour=255,0,0     top_copper.grb\n"
            "         -colour=0,128,0,200 top_solder_mask.grb\n"
            "         -colour=0,0,255     board_outline.grb\n"
            "\n"
            "The -silentexit option disables the pause on exit.\n"
            "The -nowarnings option disables deprecated feature warnings.\n"
            "\n"
            "The -CMYK option translates the output PDF to use the CMYK colour space.\n"
            "The colours can still be specified using -colour and -background,\n"
            "but this is not quite accurate.  For more accurate colour control,\n"
            "use -colourCMYK and -backgroundCMYK instead.\n"
            "\n"
            "The -colour (in RGB) uses components in the range 0 to 255, whereas\n"
            "the -colourCMYK uses components in the range 0 to 100.  This is true\n"
            "for the Alpha component as well.\n"
            "\n"
            "The optional -background colour is either transparent or opaque.  The\n"
            "threshold is 50%% (i.e. A=128 for RGB and A=50 for CMYK).\n"
            "Set it just before the target page is created.\n"
            "\n"
            "The -strokes2fills option converts all strokes to fills for the next\n"
            "file, thereby converting outlines to areas.  It resets to default\n"
            "after that file.\n"
            "\n"
            "The -name_is_filename option forces the PDF bookmarks to use\n"
            "the filename instead of the IN or LN commands.\n"
            "\n"
            "The -page_size option takes global effect and can have one of 4 values:\n"
            "  \"extents\", \"A3\", \"A4\" or \"letter\"\n"
            "\n"
            "The -orientation and -scale_to_fit options only take effect\n"
            "on standard paper sizes (i.e. A3, A4 and letter).\n"
            "\n"
            "The -next_page_size, -next_orientation and -next_scale_to_fit options\n"
            "only take effect for the next page created.  Define before calling the\n"
            "first Gerber of that page.  These override the \"global\" options.\n",
            MAJOR_VERSION, MINOR_VERSION // These are defined in the Makefile
        );
        pauseOnExit();
        return 0;
    }

    #if defined(WINVER)
        wchar_t path[0x100];
        GetCurrentDirectory(0x100, path);
        for(j = 0; path[j]; j++);

        if(path[j-1] != L'\\'){
            path[j++] = L'\\';
            path[j  ] = 0;
        }
    #elif defined(NIX)
        char path[0x100];
        GetCurrentDirectory(0x100, path);
        for(j = 0; path[j]; j++);

        if(path[j-1] != '/'){
            path[j++] = '/';
            path[j  ] = 0;
        }
    #endif

    // For each argument...
    for(arg = 1; arg < argc; arg++){
        // Check for options
        if(argv[arg][0] == '-'){
            if(string_start(argv[arg]+1, "output=")){
                output_file_name.assign(argv[arg]+8);

            }else if(string_start(argv[arg]+1, "colour=")){
                int i = 8;
                int R, G, B, A;
                if(!get_int(argv[arg], &i, &R)) continue;
                if(!get_int(argv[arg], &i, &G)) continue;
                if(!get_int(argv[arg], &i, &B)) continue;
                if(argv[arg][i]){
                    if(!get_int(argv[arg], &i, &A)) continue;
                }else{
                    A = 255;
                }
                if(R < 0 || R > 255) continue;
                if(G < 0 || G > 255) continue;
                if(B < 0 || B > 255) continue;
                if(A < 0 || A > 255) continue;
                engine.dark.use_cmyk = false;
                engine.dark.R = R/255.0;
                engine.dark.G = G/255.0;
                engine.dark.B = B/255.0;
                engine.dark.A = A/255.0;

            }else if(string_start(argv[arg]+1, "colourCMYK=")){
                int i = 12;
                int C, M, Y, K, A;
                if(!get_int(argv[arg], &i, &C)) continue;
                if(!get_int(argv[arg], &i, &M)) continue;
                if(!get_int(argv[arg], &i, &Y)) continue;
                if(!get_int(argv[arg], &i, &K)) continue;
                if(argv[arg][i]){
                    if(!get_int(argv[arg], &i, &A)) continue;
                }else{
                    A = 100;
                }
                if(C < 0 || C > 100) continue;
                if(M < 0 || M > 100) continue;
                if(Y < 0 || Y > 100) continue;
                if(K < 0 || K > 100) continue;
                if(A < 0 || A > 100) continue;
                engine.dark.use_cmyk = true;
                engine.dark.C = C/100.0;
                engine.dark.M = M/100.0;
                engine.dark.Y = Y/100.0;
                engine.dark.K = K/100.0;
                engine.dark.A = A/100.0;

            }else if(string_start(argv[arg]+1, "background=")){
                int i = 12;
                int R, G, B, A;
                if(!get_int(argv[arg], &i, &R)) continue;
                if(!get_int(argv[arg], &i, &G)) continue;
                if(!get_int(argv[arg], &i, &B)) continue;
                if(argv[arg][i]){
                    if(!get_int(argv[arg], &i, &A)) continue;
                }else{
                    A = 255;
                }
                if(R < 0 || R > 255) continue;
                if(G < 0 || G > 255) continue;
                if(B < 0 || B > 255) continue;
                if(A < 0 || A > 255) continue;
                engine.light.use_cmyk = false;
                if(A < 128){
                    engine.light.R = 1.0;
                    engine.light.G = 1.0;
                    engine.light.B = 1.0;
                    engine.light.A = 0.0;
                }else{
                    engine.light.R = R/255.0;
                    engine.light.G = G/255.0;
                    engine.light.B = B/255.0;
                    engine.light.A =     1.0;
                }

            }else if(string_start(argv[arg]+1, "backgroundCMYK=")){
                int i = 16;
                int C, M, Y, K, A;
                if(!get_int(argv[arg], &i, &C)) continue;
                if(!get_int(argv[arg], &i, &M)) continue;
                if(!get_int(argv[arg], &i, &Y)) continue;
                if(!get_int(argv[arg], &i, &K)) continue;
                if(argv[arg][i]){
                    if(!get_int(argv[arg], &i, &A)) continue;
                }else{
                    A = 100;
                }
                if(C < 0 || C > 100) continue;
                if(M < 0 || M > 100) continue;
                if(Y < 0 || Y > 100) continue;
                if(K < 0 || K > 100) continue;
                if(A < 0 || A > 100) continue;
                engine.light.use_cmyk = true;
                if(A < 50){
                    engine.light.C = 0.0;
                    engine.light.M = 0.0;
                    engine.light.Y = 0.0;
                    engine.light.K = 0.0;
                    engine.light.A = 0.0;
                }else{
                    engine.light.C = C/100.0;
                    engine.light.M = M/100.0;
                    engine.light.Y = Y/100.0;
                    engine.light.K = K/100.0;
                    engine.light.A = 1.0;
                }

            }else if(!strcmp(argv[arg]+1, "combine")){
                engine.combine = true;
                engine.new_page = true;

            }else if(!strcmp(argv[arg]+1, "nocombine")){
                engine.combine = false;

            }else if(!strcmp(argv[arg]+1, "mirror")){
                engine.mirror = true;

            }else if(!strcmp(argv[arg]+1, "nomirror")){
                engine.mirror = false;

            }else if(!strcmp(argv[arg]+1, "nowarnings")){
                gerber::warnings = false;

            }else if(!strcmp(argv[arg]+1, "silentexit")){
                silent_exit = true;

            }else if(!strcmp(argv[arg]+1, "CMYK")){
                engine.use_cmyk = true;

            }else if(!strcmp(argv[arg]+1, "strokes2fills")){
                engine.convert_strokes_to_fills = true;

            }else if(!strcmp(argv[arg]+1, "name_is_filename")){
                engine.name_is_filename = true;

            }else if(string_start(argv[arg]+1, "page_size=")){
                if     (!strcmp(argv[arg]+11, "extents")) engine.page_size = Engine::PageSize::Extents;
                else if(!strcmp(argv[arg]+11, "A3"     )) engine.page_size = Engine::PageSize::A3;
                else if(!strcmp(argv[arg]+11, "A4"     )) engine.page_size = Engine::PageSize::A4;
                else if(!strcmp(argv[arg]+11, "letter" )) engine.page_size = Engine::PageSize::Letter;
                else printf("Error: Only \"extents\", \"A3\", \"A4\" and \"letter\"\n"
                                        "       page sizes are supported\n");

            }else if(string_start(argv[arg]+1, "orientation=")){
                if     (!strcmp(argv[arg]+13, "portrait" )) engine.orientation = Engine::PageOrientation::Portrait;
                else if(!strcmp(argv[arg]+13, "landscape")) engine.orientation = Engine::PageOrientation::Landscape;
                else printf("Error: Only \"portrait\" and \"landscape\"\n"
                                        "       orientations are supported\n");

            }else if(!strcmp(argv[arg]+1, "scale_to_fit")){
                engine.scale_to_fit = true;

            }else if(string_start(argv[arg]+1, "next_page_size=")){
                if     (!strcmp(argv[arg]+16, "extents")) engine.next_page_size = Engine::PageSize::Extents;
                else if(!strcmp(argv[arg]+16, "A3"     )) engine.next_page_size = Engine::PageSize::A3;
                else if(!strcmp(argv[arg]+16, "A4"     )) engine.next_page_size = Engine::PageSize::A4;
                else if(!strcmp(argv[arg]+16, "letter" )) engine.next_page_size = Engine::PageSize::Letter;
                else printf("Error: Only \"extents\", \"A3\", \"A4\" and \"letter\"\n"
                                        "       page sizes are supported\n");

            }else if(string_start(argv[arg]+1, "next_orientation=")){
                if     (!strcmp(argv[arg]+18, "portrait" )) engine.next_orientation = Engine::PageOrientation::Portrait;
                else if(!strcmp(argv[arg]+18, "landscape")) engine.next_orientation = Engine::PageOrientation::Landscape;
                else printf("Error: Only \"portrait\" and \"landscape\"\n"
                                        "       orientations are supported\n");

            }else if(!strcmp(argv[arg]+1, "next_scale_to_fit")){
                engine.next_scale_to_fit = true;
            }
            continue; // handle the next argument
        }

        // Read the gerber
        file_name.assign(argv[arg]);
        if(file_name.length() < 2){
            engine.convert_strokes_to_fills = false;
            continue;
        }
        #if defined(WINVER)
            if(file_name[1] != '\\' && file_name[1] != ':'){
                file_name.insert(0, toolbox::unicode::to_utf8((const char16_t*)path));
            }
        #elif defined(NIX)
            if(file_name[0] != '/'){
                file_name.insert(0, path);
            }
        #endif

        result = engine.run(file_name.c_str(), argv[arg]);
        if(result){
            pauseOnExit();
            return result;
        }
    }

    if(!output_file_name.length()){
        output_file_name.assign(file_name.c_str());
    }else{
        #if defined(WINVER)
            if(output_file_name[1] != '\\' && output_file_name[1] != ':'){
                output_file_name.insert(0, toolbox::unicode::to_utf8((const char16_t*)path));
            }
        #elif defined(NIX)
            if(output_file_name[0] != '/'){
                output_file_name.insert(0, path);
            }
        #endif
    }
    output_file_name.append(".pdf");

    engine.finish(output_file_name.c_str());

    pauseOnExit();
    return 0;
}
//------------------------------------------------------------------------------

