minor

What one test alone uses and its body cannot hold, as a template or the table of cases of a
parameterized suite of one test, stands right above that test, not in its fixture header
(testing.md TS-36). A test is then read without a second file open, as TS-40 asks of the values
of its case. What its body can hold stays in its body.

`house-test-file` lets such a declaration pass: one that the file names only from its own start
up to the end of the test right below it. A declaration that another test uses as well, or one
that stands above another test than the one that uses it, is reported as before. Whether the
body could have held it is left to review.

On the update: nothing to do. A declaration moved into a fixture header only because one test
needs it can move back above that test.
