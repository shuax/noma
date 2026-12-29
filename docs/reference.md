# Noma 0.1 reference

[Home](../README.md) · [简体中文](README.zh-CN.md) · [AI agent guide](../AI.md) · [Compiler](../src/compiler.noma)

**No Manual Authoring** is the premise of the project. Humans provide the intent. AI generates Noma source. The compiler checks the bytes it receives. It has no author detector, keys or network service.

## Source format

Files use UTF-8 without a BOM, LF after every line, four ASCII spaces per indentation level and no trailing spaces. Use double quotes for strings. A top-level comment begins with `#` followed by one space. Define functions before top-level statements.

Each physical line, including a blank line, ends in 24 bytes of metadata before the LF.

1. Set `h = 2 * line_number + last`. Line numbers start at 1. Only the last line has `last = 1`.
2. For each UTF-8 byte `b` of the line, including indentation and excluding the marker and LF, set `h = (257 * h + b) % 2147483647`.
3. Write the eight hexadecimal digits of `h`, least significant first, using U+FE00 through U+FE0F for digits 0 through 15.

Moving a line changes the expected marker. Deleting the final line leaves the preceding line with the wrong flag. Checksums are public and can be regenerated. Keep Git line-ending conversion disabled for `*.noma`.

## Language

- Functions take positional arguments. They can call themselves and functions declared later. Falling through returns 0. Top-level statements and each function have separate locals.
- Use `if`, `elif`, `else`, `while` and `return`. Zero, empty byte strings and empty lists are false. `and` and `or` short-circuit.
- Integers are signed 64-bit values. Decimal literals go up to 2147483647. Both `/` and `//` truncate toward zero. Use `int` to parse a longer decimal string.
- Indexing starts at zero. Strings contain bytes. `len("你好")` returns 6. `part(s, i, j)` takes bytes from index i up to but excluding j.
- `list()`, `push(items, value)`, `put(items, index, value)` and `join(items)` cover the list operations used in the compiler. See [the language tests](../tests/core.noma).

## What runs your program

The [compiler](../src/compiler.noma) validates source, parses expressions and blocks, generates stack bytecode and packages the result for a selected target. Each output contains a [VM](../src/vm.c) and a [platform adapter](../src/platform.h). The adapter calls Windows system DLLs, Linux ARM system calls or WASI Preview 1. A WASI host running the compiler must expose its working directory as file descriptor 3.

The packager fills a 16 KiB or 256 KiB slot. Its 12-byte header contains `NBC1`, the bytecode length and the template bundle length as little-endian 32-bit values. A compiler carries the templates for all four targets. Ordinary programs omit them. Oversized programs are rejected.

The Noma compiler can recompile its own bytecode. Building a program reuses the bundled C runtime for the selected target. The compiler does not translate C.

For changes to the C runtime only, [tools/rebuild-vm.ps1](../tools/rebuild-vm.ps1) uses Clang, LLD and the Windows SDK to build the templates. It packages them with the existing `noma.exe`, runs the language tests and leaves the result in `build/rebuilt.exe`. Normal use requires only the bundled executable and a valid Noma file.
