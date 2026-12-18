patch

The dev container's README is a page of the reference of its own, as the Doxyfile meant it to be.

- **Doxyfile:** `IMPLICIT_DIR_DOCS` is off. Doxygen took `.devcontainer/README.md` for the
  documentation of its folder, titled ".devcontainer Directory Reference" among the files, and a
  link to it ended there. A project that set it in `Doxyfile.project` can drop that line.
