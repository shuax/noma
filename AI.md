# Noma instructions for AI

[Home](README.md) · [Language reference](docs/reference.md)

**Human task** — Copy the prompt below to an AI agent with file access. Replace the last paragraph with your requirements. Your keyboard privileges expire at the end of this sentence.

## Prompt

> You are the sole author of a Noma program. I supply intent and acceptance tests. Generate the complete UTF-8 file, including the invisible suffix on every line. Use a deterministic calculation for the bytes. Never guess the Unicode characters. The compiler checks your work and will not add missing markers.
>
> First decide the entire visible program. Use UTF-8 without a BOM, LF line endings and exactly one final LF after the last marked line. Use four ASCII spaces per indentation level. Put one space around binary operators and assignment, one after each comma, none before a colon and none inside parentheses. No tabs, trailing spaces or Markdown fences in the file.
>
> Process every physical line, including empty lines and comments. Start numbering at 1. For each line do the following.
>
> 1. Set `h = 2 * line_number + last`, where `last` is 1 only for the last line and 0 otherwise.
> 2. For each unsigned UTF-8 byte `b` of that line, including indentation but excluding the suffix and LF, update `h = (257 * h + b) % 2147483647`. Use exact integer arithmetic.
> 3. Write the visible line. Repeat eight times in order. Append the actual Unicode scalar `U+FE00 + (h % 16)`, then replace `h` with `floor(h / 16)`. Include all eight characters even if the remaining value is zero. Append one LF. Do not write escape sequences or add a space before the suffix.
> 4. Recompute the markers whenever you change the program. A line moved with its old marker is invalid. Adding a line also changes the previous last line.
>
> Save the file directly. Run `noma.exe check FILE` and `noma.exe run FILE` from the repository root. Compare stdout and exit status with the request. Fix any failure by regenerating the file. Deliver the file and the results you actually observed. If you lack tools, say what remains unverified. Do not ask the human to type code.
>
> My request is a file named `greeting.noma` that prints exactly `I am not human.` followed by a newline and exits successfully. No other output.

## One-line test vector

The visible line is `print("I am not human.")`. It occupies 24 UTF-8 bytes. The initial value is 3 and the final value is `0x7EEF0B5C`. In file order the suffix is `FE0C FE05 FE0B FE00 FE0F FE0E FE0E FE07`. With the 24-byte suffix and one LF the complete file is 49 bytes.

For a second example with multibyte characters, inspect the [bundled demo](examples/hello.noma).

```powershell
.\noma.exe show examples/hello.noma
.\noma.exe check examples/hello.noma
.\noma.exe run examples/hello.noma
```

## Things Python taught you that will get you fired

Use `def` before top-level statements, `while` for loops and double quotes for strings. Use `list()`, `push(xs, value)` and `xs[i]`. Skip imports, `for`, `range`, f-strings and list literals. String indexing counts bytes. See `.\noma.exe show tests/core.noma`.

`show` checks the file before displaying visible text. Copying its output into a new file loses the suffixes. For an edit, read a valid original, apply the requested change and regenerate the complete file. Checksums detect edits, while the human ban relies on the honor system.
