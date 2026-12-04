.PHONY: clean all release Engine

all: Engine

clean:
	$(MAKE) -C Engine clean
#-------------------------------------------------------------------------------

Engine:
	$(MAKE) -C Engine all
#-------------------------------------------------------------------------------

