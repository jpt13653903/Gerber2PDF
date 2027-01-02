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

.PHONY: clean all test FORCE
.SECONDARY:

all: $(Output)$(ext)

clean:
	rm -rf $(Output)$(ext) $(obj)
	$(MAKE) -C src/external/toolbox clean
	cd src/external/zlib; git clean -xdf

test: all
	$(Output)$(ext) docs/examples/USB\ PIC/job.yaml
	explorer "docs\\examples\\USB PIC\\Output.pdf" || true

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

