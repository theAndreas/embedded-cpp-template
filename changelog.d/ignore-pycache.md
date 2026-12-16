patch

`.gitignore` ignores `__pycache__/`, which Python writes beside a script of `tools/` that another
imports, as `doc_form.py` imports `comment_case.py`: it showed as untracked after `make lint`, and
could be committed by mistake.
