PNGs += Icon-16.png
PNGs += Icon-24.png
PNGs += Icon-32.png
PNGs += Icon-48.png
PNGs += Icon-64.png
PNGs += Icon-128.png
PNGs += Icon-256.png

.PHONY: clean all FORCE
.SECONDARY:

all: Icon.ico

clean:
	rm *.ico *.png

Icon.ico: $(PNGs)
	# winget install ImageMagick.ImageMagick
	magick $^ $@

Icon-%.png: ../../Icon/Icon.svg
	# winget install Inkscape.Inkscape
	# And then add Inkscape to the system path
	inkscape --export-area-page --export-width=$* --export-filename=$@ $<
