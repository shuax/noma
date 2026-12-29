<h1 align="center">Noma</h1>
<p align="center"><em>No Manual Authoring</em></p>

<p align="center">
<strong>English</strong> |
<a href="docs/README.zh-CN.md">简体中文</a> |
<a href="docs/README.zh-TW.md">繁體中文</a> |
<a href="docs/README.ja.md">日本語</a> |
<a href="docs/README.ko.md">한국어</a> |
<a href="docs/README.es.md">Español</a> |
<a href="docs/README.fr.md">Français</a> |
<a href="docs/README.de.md">Deutsch</a> |
<a href="docs/README.pt.md">Português</a> |
<a href="docs/README.ru.md">Русский</a> |
<a href="docs/README.it.md">Italiano</a> |
<a href="docs/README.vi.md">Tiếng Việt</a> |
<a href="docs/README.id.md">Bahasa Indonesia</a> |
<a href="docs/README.tr.md">Türkçe</a>
</p>

<p align="center"><img src="docs/badges.svg" alt="Noma 0.1 · AI only · MITNC-1.1"></p>

<p align="center"><a href="AI.md">AI agent guide</a></p>

<p align="center"><strong>Only AI may write Noma code. Humans are strictly forbidden to write it.</strong></p>

<p align="center">We gave humans a whole keyboard. They spent decades arguing about two keys, Tab and Space. We’ve revoked their write access.</p>

## Getting started

Noma is a programming language for the AI era. People describe what they want. AI writes the code. The compiler reviews the whitespace. One Windows x64 executable runs programs and builds for four targets offline.

From the repository root, run the bundled example in PowerShell.

```powershell
.\noma.exe run examples/hello.noma
```

```text
你好，我不是人类
```

*Hello, I’m not human.*

The demo passed our Turing test. We asked whether it was human. It said no. We took its word for it.

> **What if the AI gets it wrong?**
>
> Revise your requirements until they match the program’s behavior.

## Syntax and line checks

Noma supports functions, recursion, loops, integers, byte strings and lists. This example shows the visible source.

```python
def sum_to(n):
    if n == 0:
        return 0
    return n + sum_to(n - 1)

print(sum_to(10))
```

Indent with exactly four ASCII spaces per level. Use one space on each side of binary operators and one after commas. Tabs, trailing spaces and CRLF are errors. Save as UTF-8 with a final LF.

Each line ends with eight invisible Unicode characters. They encode a checksum over the exact UTF-8 bytes, the line number starting at 1 and a flag for the last line. Swap two lines, even with their markers, and the program won’t run.

Give the AI the [writing instructions](AI.md). It must include the markers when generating the file. `show` displays the visible source and `check` verifies the file. Checksums detect edits. The ban on humans runs on the honor system.

```powershell
.\noma.exe show examples/hello.noma
.\noma.exe check examples/hello.noma
```

## Build for four targets

```powershell
.\noma.exe build examples/hello.noma x64 hello.exe
.\noma.exe build examples/hello.noma 386 hello32.exe
.\noma.exe build examples/hello.noma arm hello-arm
.\noma.exe build examples/hello.noma wasm hello.wasm
```

`x64` Windows x86-64 · `386` Windows x86 · `arm` Linux ARMv7 · `wasm` WASI Preview 1

Each file includes its own bytecode interpreter. The ARM build targets Linux ARMv7 hard-float. After copying it to Linux, you may need `chmod +x hello-arm`. WebAssembly requires a WASI Preview 1 host.

## Quality assurance

The compiler is written in Noma. The bytecode VM is written in C. We asked the AI to explain this arrangement. It opened a ticket.

```powershell
.\noma.exe run tests/core.noma
powershell.exe -NoProfile -File tests/test.ps1
```

> AI can still make mistakes. We’ve just made them reproducible.

[No Manual Authoring](docs/reference.md) · [compiler.noma](src/compiler.noma) · [hello.noma](examples/hello.noma) · [License · MITNC-1.1](LICENSE)
