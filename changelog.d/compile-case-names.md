patch

testing.md TS-5 names the cases of `test/compile_fail/` and `test/compile_warn/` too: after the
misuse each shows, in the form of what it misuses, as the file's name is that of its test in
CTest. A misuse of a class is in upper camel case, `BitOfBool.cpp`; one of a family of functions
or a macro in lower case, joined by `_`, `dropped_result.cpp`. The cases of the template already
are.

On the update: nothing to do; a case named otherwise can be renamed when it is next touched.
