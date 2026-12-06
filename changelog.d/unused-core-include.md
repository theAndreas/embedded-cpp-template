minor

`house-unused-core-include` reports an include of the core's header that a file does not use. A
minor version: a project meets a finding where a file includes `Arduino.h` or `<avr/io.h>` and
names nothing of the core, its variant or the part's registers, and removes the include, as the
fix-it does; any other has nothing to do.

- **An unused include of the core's header, checked (CodingStyle F-5):** `misc-include-cleaner`
  leaves out every header its option `IgnoreHeaders` lists, the core's, the variants' and
  avr-libc's of a part's registers, used or not, so that a header of `src/` that included
  `Arduino.h` without using it passed `make tidy`, while clangd, which reads it against the mock,
  reported it. MaxMatrix had four (its #190). The new check of the house module reads the same
  list: an include of a header it names is reported where the file names nothing that a header of
  the list declares, as a function, a variable, a member, a type or a macro, `Serial`, `F()`,
  `HIGH`, `A0` or `PORTB`, a macro tested by `#ifdef` or named in a `#define` among them, nor
  defines a function one of them declares, as `setup()`; `uint8_t` does not count, though the core
  includes `<stdint.h>`. An include whose line says `IWYU pragma: keep` or `export` passes, a
  block of `begin_keep` and `end_keep` does not. The
  pass of the includes of each header runs it beside `misc-include-cleaner`, each where the
  `.clang-tidy` of the header's folder turns it on, and the sources read it with the other checks;
  the `-include Arduino.h` of a sketch is no include of the file. Of the two ways ROADMAP I-16
  named, the core's header kept out of the list reported four of five headers that use the core,
  and the host's database failed on every header that names what the mock lacks.
  `tests/tidy_module/unused_core_include/` holds its cases, one file each, and `tests/check.sh`
  gives the demo a header that includes the core and names nothing of it. ROADMAP C-19.
