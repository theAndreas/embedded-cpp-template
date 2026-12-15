minor

What one test alone uses and its body cannot hold, as a template or the table of cases of a
parameterized suite of one test, stands right above that test, not in its fixture header
(testing.md TS-36). A test is then read without a second file open, as TS-40 asks of the values
of its case. What its body can hold stays in its body.

`house-test-file` lets such a declaration pass: one that the file names, outside the declaration
itself, only up to the end of the body of the test right below it, or in a macro of that test's
own suite, as its instances, before the next test. A declaration that another test uses as well, through an
alias or a member too, one that stands above another test than the one that uses it, and one
that nothing uses, are reported as before. An overloaded operator and a `PrintTo()` are always
reported, as GoogleTest calls them from its own templates, where the check does not see a use.
Whether the body could have held the declaration is left to review, and so is a type that the
list of a typed suite names through an alias above the test: the check does not follow the alias
to the types of the list.

On the update: nothing to do. A declaration moved into a fixture header only because one test
needs it can move back above that test.
