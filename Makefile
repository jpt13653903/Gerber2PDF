Options += -std=c++20 -Wall -fexceptions -O2

ifeq ($(OS), Windows_NT)
  CXX       = x86_64-w64-mingw32-g++
  obj       = obj_win
  Output    = bin/Gerber2PDF.exe
  Options  += -municode
  Resources = $(obj)/resources/resource.res
else
  CXX       = g++
  obj       = obj_lin
  Output    = bin/Gerber2PDF
  Resources =
endif
#-------------------------------------------------------------------------------

Includes += -Iexternal/toolbox/Cpp
Includes += -Iexternal
Includes += -Isrc
Includes += -Isrc/gerber
Includes += -Isrc/pdf
#-------------------------------------------------------------------------------

LibInclude += -L$(obj)
Libraries  += -lEngine

LibInclude += -Lexternal/zlib
Libraries  += -lz
#-------------------------------------------------------------------------------

Version = -DMAJOR_VERSION=2 -DMINOR_VERSION=0

Source  += $(shell find external/toolbox/cpp -iname "*.cpp")
Source  += $(shell find src                  -iname "*.cpp")

Objects := $(Source:%.cpp=$(obj)/%.o)

Headers  = $(shell find . -iname "*.h")
#-------------------------------------------------------------------------------

.PHONY: clean all FORCE
.SECONDARY:

all: $(Output)

clean:
	rm -rf $(Output) $(obj)
	cd external/zlib; git clean -xdf

FORCE:
#-------------------------------------------------------------------------------

# Binaries

$(Output): apps/Gerber2PDF/main.cpp apps/Gerber2PDF/main.h $(obj)/libEngine.a external/zlib/zlib.h external/zlib/libz.a $(Resources)
	mkdir -p bin
	$(CXX) $(Options) $(Version) $(Includes) $< -s $(Resources) $(LibInclude) $(Libraries) -o $@
#-------------------------------------------------------------------------------

# Libraries

$(obj)/libEngine.a: $(Objects)
	mkdir -p $(@D)
	ar -rcs $@ $(Objects)

ifeq ($(OS), Windows_NT)
external/zlib/libz.a: FORCE
	$(MAKE) -C external/zlib -f win32/Makefile.gcc
else
external/zlib/libz.a: FORCE
	cd external/zlib ; \
		./configure && \
		make
endif
#-------------------------------------------------------------------------------

# Objects

$(obj)/%.o: %.cpp $(Headers)
	mkdir -p $(@D)
	$(CXX) $(Options) $(Version) $(Defines) -c $(Includes) $< -o $@
#-------------------------------------------------------------------------------

# Resources

$(obj)/%.res: %.rc
	mkdir -p $(@D)
	windres.exe -J rc -O coff -i $< -o $@
#-------------------------------------------------------------------------------

