# Writing style checks

`tools/style_check.py` checks prose against the local `banned.txt` word list and warns about a common repetitive sentence pattern. Warnings do not change the exit code. The checker does not require external word lists.

Run `python3 tools/style_check.py path/to/document.md` to check a document. Use `--quiet-warnings` to print errors only. Prefer clear, specific technical explanations and review warnings in context.
