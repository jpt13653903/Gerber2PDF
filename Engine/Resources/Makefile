PNGs = $(shell find ../../Icon -iname "*.png")

.PHONY: clean all FORCE
.SECONDARY:

all: Icon.ico

Icon.ico: $(PNGs)
	magick $^ $@

