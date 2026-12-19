- Step-and-repeat is broken.  Do differently in the new implementation.
    - Ref Spec 4.12
    - It should step Y, then X, so swap the order of the `for` loops.
    - It should work in blocks, so buffer the SR block in an XObject, then
      call that multiple times: Y in the inner loop, X in the outer loop.

- Service the TODO's in the root Readme.md
