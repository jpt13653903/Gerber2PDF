PNGs += png/Gerber2PDF-16.png
PNGs += png/Gerber2PDF-24.png
PNGs += png/Gerber2PDF-32.png
PNGs += png/Gerber2PDF-48.png
PNGs += png/Gerber2PDF-64.png
PNGs += png/Gerber2PDF-128.png
PNGs += png/Gerber2PDF-256.png

.PHONY: clean all FORCE
.SECONDARY:

all: Gerber2PDF.ico

clean:
	rm -rf *.ico png

Gerber2PDF.ico: $(PNGs)
	@# winget install ImageMagick.ImageMagick
	magick $^ $@

png/Gerber2PDF-%.png: Gerber2PDF.svg
	@# winget install Inkscape.Inkscape
	@# And then add Inkscape to the system path
	@mkdir -p png
	inkscape --export-area-page --export-width=$* --export-filename=$@ $<
