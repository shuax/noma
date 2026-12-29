<h1 align="center">Noma</h1>
<p align="center"><em>No Manual Authoring</em></p>

<p align="center">
<a href="../README.md">English</a> |
<strong>简体中文</strong> |
<a href="README.zh-TW.md">繁體中文</a> |
<a href="README.ja.md">日本語</a> |
<a href="README.ko.md">한국어</a> |
<a href="README.es.md">Español</a> |
<a href="README.fr.md">Français</a> |
<a href="README.de.md">Deutsch</a> |
<a href="README.pt.md">Português</a> |
<a href="README.ru.md">Русский</a> |
<a href="README.it.md">Italiano</a> |
<a href="README.vi.md">Tiếng Việt</a> |
<a href="README.id.md">Bahasa Indonesia</a> |
<a href="README.tr.md">Türkçe</a>
</p>

<p align="center"><img src="badges.svg" alt="Noma 0.1 · AI only · MITNC-1.1"></p>

<p align="center"><a href="../AI.md">给 AI 的提示词 (English)</a></p>

<p align="center"><strong>只允许 AI 编写 Noma 代码，严禁人类手写。</strong></p>

<p align="center">我们给了人类一整把键盘。几十年过去了，他们还在争论该按 Tab 还是空格。经研究决定，收回人类的代码写入权限。</p>

## 快速开始

Noma 是一门为 AI 时代发明的编程语言。人类提需求，AI 写代码，编译器负责审判空格。一个 Windows x64 可执行文件就能离线运行程序，为四个平台编译。

在仓库根目录打开 PowerShell，运行自带的示例。

```powershell
.\noma.exe run examples/hello.noma
```

```text
你好，我不是人类
```

这个示例已经通过了图灵测试。我们问它是不是人类，它说不是。我们信了。

> **万一 AI 写错了怎么办？**
>
> 请修改您的需求，直到与程序的实际行为一致。

## 语法与行尾校验

Noma 支持函数、递归、循环、整数、字节串和列表。下面展示源码的可见部分。

```python
def sum_to(n):
    if n == 0:
        return 0
    return n + sum_to(n - 1)

print(sum_to(10))
```

每层缩进严格使用四个 ASCII 空格。二元运算符两侧各留一个空格，逗号后留一个空格。Tab、行尾空格和 CRLF 均会报错。使用 UTF-8 编码并以 LF 结尾。

校验范围包括本行的 UTF-8 原始字节、从 1 开始的行号，以及该行是否为末行。即使连同标记一起交换两行，程序也会拒绝运行。每行末尾的八个不可见 Unicode 字符保存校验值。

把[这段提示词](../AI.md)交给 AI，让它在生成文件时写好每行标记。`show` 查看可见源码，`check` 校验文件。校验能发现改动，禁止人类执笔主要靠人类自觉。

```powershell
.\noma.exe show examples/hello.noma
.\noma.exe check examples/hello.noma
```

## 为四个目标编译

```powershell
.\noma.exe build examples/hello.noma x64 hello.exe
.\noma.exe build examples/hello.noma 386 hello32.exe
.\noma.exe build examples/hello.noma arm hello-arm
.\noma.exe build examples/hello.noma wasm hello.wasm
```

`x64` Windows x86-64 · `386` Windows x86 · `arm` Linux ARMv7 · `wasm` WASI Preview 1

每个文件都内置字节码解释器。ARM 版面向 Linux ARMv7 硬浮点环境，复制过去后可能需要执行 `chmod +x hello-arm`。WebAssembly 版需要支持 WASI Preview 1 的宿主。

## 质量保证

编译器用 Noma 写，字节码虚拟机用 C 写。我们请 AI 解释一下这种安排，它给我们提了个工单。

```powershell
.\noma.exe run tests/core.noma
powershell.exe -NoProfile -File tests/test.ps1
```

> AI 当然也会犯错。好消息是，现在错误可以稳定复现了。

[No Manual Authoring](reference.md) · [compiler.noma](../src/compiler.noma) · [hello.noma](../examples/hello.noma) · [许可 · MITNC-1.1](../LICENSE)
