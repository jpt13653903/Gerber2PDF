- Detect "yaml" by using the filename extension,
  so that the user doesn't need to add the "-job=" prefix

- How would one cut holes into a layer?
  I basically want to binary subtract the drill layer from the copper layer.
  Maybe support a combination type thing -- in one "file" node, specify a
  subtract operation...  Something like:

```yaml
pages:
  - name: Top
    combine:
      - file: board_outline.grb
        strokes_to_fills: true
        subtract:
          - board_outline.grb
          - drill_file.drl.grb
        colour: *fr4
      - file: top_copper.grb
        subtract: drill_file.drl.grb
        colour: *copper
```

- Step-and-repeat is broken.  Do differently in the new implementation.
    - Ref Spec 4.12
    - It should step Y, then X, so swap the order of the `for` loops.
    - It should work in blocks, so buffer the SR block in an XObject, then
      call that multiple times: Y in the inner loop, X in the outer loop.

- Update the Readme, showcasing all the new features.  Add screenshots from real PDF output.
