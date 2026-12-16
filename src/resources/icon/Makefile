PNGs += png/gerber2pdf-16.png
PNGs += png/gerber2pdf-24.png
PNGs += png/gerber2pdf-32.png
PNGs += png/gerber2pdf-48.png
PNGs += png/gerber2pdf-64.png
PNGs += png/gerber2pdf-128.png
PNGs += png/gerber2pdf-256.png

.PHONY: clean all FORCE
.SECONDARY:

all: gerber2pdf.ico

clean:
	rm -rf *.ico png

gerber2pdf.ico: $(PNGs)
	@# winget install ImageMagick.ImageMagick
	magick $^ $@

png/gerber2pdf-%.png: gerber2pdf.svg
	@# winget install Inkscape.Inkscape
	@# And then add Inkscape to the system path
	@mkdir -p png
	inkscape --export-area-page --export-width=$* --export-filename=$@ $<
