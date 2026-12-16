- Detect "yaml" by using the filename extension,
  so that the user doesn't need to add the "-job=" prefix

- Step-and-repeat is broken.  Do differently in the new implementation.
    - Ref Spec 4.12
    - It should step Y, then X, so swap the order of the `for` loops.
    - It should work in blocks, so buffer the SR block in an XObject, then
      call that multiple times: Y in the inner loop, X in the outer loop.

- Update the Readme, showcasing all the new features.  Add screenshots from real PDF output.
