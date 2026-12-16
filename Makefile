Options += -std=c++20 -Wall -fexceptions -O2 -MMD -MP
Output   = bin/gerber2pdf

ifeq ($(OS), Windows_NT)
  CXX       = x86_64-w64-mingw32-g++
  obj       = obj_win
  ext       = .exe
  Options  += -municode
  Resources = $(obj)/src/resources/resource.res
else
  CXX       = g++
  obj       = obj_lin
  Resources =
endif
#-------------------------------------------------------------------------------

Includes += -Isrc/external/toolbox
Includes += -Isrc/external
Includes += -Isrc/components
#-------------------------------------------------------------------------------

LibInclude  += -L$(obj)
Libraries   += -lEngine
LibArchives += $(obj)/libEngine.a

LibInclude  += -Lsrc/external/toolbox/lib
Libraries   += -ltoolbox
LibArchives += src/external/toolbox/lib/libtoolbox.a

LibInclude  += -Lsrc/external/zlib
Libraries   += -lz
LibArchives += src/external/zlib/libz.a
#-------------------------------------------------------------------------------

Version = -DMAJOR_VERSION=2 -DMINOR_VERSION=0

Source  += $(shell find src/components -iname "*.cpp")
Objects := $(Source:%.cpp=$(obj)/%.o)
#-------------------------------------------------------------------------------

.PHONY: clean all test_cli test_yaml FORCE
.SECONDARY:

all: $(Output)$(ext)

clean:
	rm -rf $(Output)$(ext) $(obj)
	$(MAKE) -C src/external/toolbox clean
	cd src/external/zlib; git clean -xdf

test_cli: all
	$(Output)$(ext)                                      \
        -nowarnings                                      \
        -page_size=extents                               \
        -silentexit                                      \
        -output=Output                                   \
        -combine                                         \
          -colour=0,128,0         top_copper.grb         \
          -colour=135,157,175,200 top_solder_mask.grb    \
          -colour=191,191,0,200   top_silk.grb           \
          -colour=255,255,255     drill_file.drl.grb     \
          -colour=0,0,0           board_outline.grb      \
        -combine -mirror                                 \
          -colour=0,128,0         bottom_copper.grb      \
          -colour=135,157,175,200 bottom_solder_mask.grb \
          -colour=191,191,0,200   bottom_silk.grb        \
          -colour=255,255,255     drill_file.drl.grb     \
          -colour=0,0,0           board_outline.grb      \
        -combine -nomirror                               \
          -colour=0,128,0         top_copper.grb         \
          -colour=135,157,175,200 top_solder_mask.grb    \
          -colour=191,191,0,200   top_silk.grb           \
          -colour=255,255,255     drill_file.drl.grb     \
          -colour=0,0,0           board_outline.grb      \
        -mirror                                          \
          -colour=0,128,0         bottom_copper.grb      \
          -colour=135,157,175,200 bottom_solder_mask.grb \
          -colour=191,191,0,200   bottom_silk.grb        \
          -colour=255,255,255     drill_file.drl.grb     \
          -colour=0,0,0           board_outline.grb      \
        -nomirror -nocombine                             \
          top_silk.grb                                   \
          bottom_silk.grb                                \
          top_copper.grb                                 \
          bottom_copper.grb                              \
          top_solder_mask.grb                            \
          bottom_solder_mask.grb                         \
          drill_file.drl.grb                             \
          board_outline.grb

test_yaml: all
	$(Output)$(ext) -job=docs/notes/job.yaml

FORCE:
#-------------------------------------------------------------------------------

# Binaries

bin/%$(ext): src/%.cpp $(LibArchives) $(Resources)
	mkdir -p bin
	$(CXX) $(Options) $(Version) -MF $(obj)/$*.d -MT $@ $(Includes) $< -s $(Resources) $(LibInclude) $(Libraries) -o $@
#-------------------------------------------------------------------------------

# Libraries

$(obj)/libEngine.a: $(Objects)
	mkdir -p $(@D)
	rm -f $@
	ar -rcs $@ $(Objects)

src/external/toolbox/lib/libtoolbox.a: FORCE
	$(MAKE) -C src/external/toolbox CXX=$(CXX)

ifeq ($(OS), Windows_NT)
src/external/zlib/libz.a: FORCE
	$(MAKE) -C src/external/zlib -f win32/Makefile.gcc
else
src/external/zlib/libz.a: FORCE
	cd src/external/zlib ; \
		./configure && \
		make
endif
#-------------------------------------------------------------------------------

# Objects

$(obj)/%.o: %.cpp
	mkdir -p $(@D)
	$(CXX) $(Options) $(Version) $(Defines) -c $(Includes) $< -o $@
#-------------------------------------------------------------------------------

# Resources

$(obj)/%.res: %.rc
	mkdir -p $(@D)
	windres.exe -J rc -O coff -i $< -o $@
#-------------------------------------------------------------------------------

-include $(Objects:.o=.d) $(obj)/*.d
#-------------------------------------------------------------------------------

