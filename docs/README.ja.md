<h1 align="center">Noma</h1>
<p align="center"><em>No Manual Authoring</em></p>

<p align="center">
<a href="../README.md">English</a> |
<a href="README.zh-CN.md">简体中文</a> |
<a href="README.zh-TW.md">繁體中文</a> |
<strong>日本語</strong> |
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

<p align="center"><a href="../AI.md">AI エージェント向けガイド (English)</a></p>

<p align="center"><strong>Noma のコードを書けるのは AI だけです。人間による手書きは固くお断りします。</strong></p>

<p align="center">人類にはキーボードを丸ごと渡しました。それから何十年も、Tab とスペースのどちらを押すかで議論しています。審議の結果、書き込み権限を取り上げました。</p>

## はじめに

Noma は AI 時代のプログラミング言語です。人間が要望を伝え、AI がコードを書き、コンパイラが空白を裁きます。Windows x64 の実行ファイルひとつで、オフラインでの実行と 4 種類のターゲット向けビルドが可能です。

リポジトリのルートで PowerShell を開き、付属のサンプルを実行します。

```powershell
.\noma.exe run examples/hello.noma
```

```text
你好，我不是人类
```

*こんにちは、私は人間ではありません。*

サンプルはチューリングテストに合格しました。人間かどうか聞いたら、違うと答えたので信じました。

> **AI が間違えたらどうしますか？**
>
> プログラムの実際の動作に合うまで、要件を修正してください。

## 構文と行末の検査

関数、再帰、ループ、整数、バイト列、リストを使えます。次の例ではソースの可視部分だけを示します。

```python
def sum_to(n):
    if n == 0:
        return 0
    return n + sum_to(n - 1)

print(sum_to(10))
```

インデントは 1 段につき半角スペース 4 個です。二項演算子の両側とカンマの後にはスペースを 1 個ずつ入れます。タブ、行末の空白、CRLF はエラーになります。UTF-8 で保存し、最終行も LF で終えてください。

検査対象は各行の UTF-8 バイト列、1 から始まる行番号、最終行かどうかの 3 点です。マーカーごと 2 行を入れ替えても実行は拒否されます。各行の末尾にはチェックサムを表す 8 個の不可視 Unicode 文字があります。

[指示文](../AI.md)を AI に渡し、各行のマーカーも生成させてください。`show` は可視部分を表示し、`check` はファイルを検査します。作者の申告は自己責任です。

```powershell
.\noma.exe show examples/hello.noma
.\noma.exe check examples/hello.noma
```

## 4 種類のターゲット向けにビルドする

```powershell
.\noma.exe build examples/hello.noma x64 hello.exe
.\noma.exe build examples/hello.noma 386 hello32.exe
.\noma.exe build examples/hello.noma arm hello-arm
.\noma.exe build examples/hello.noma wasm hello.wasm
```

`x64` Windows x86-64 · `386` Windows x86 · `arm` Linux ARMv7 · `wasm` WASI Preview 1

各ファイルにバイトコードインタプリタが含まれます。ARM 版は Linux ARMv7 のハードフロート ABI 向けです。転送後に `chmod +x hello-arm` が必要な場合があります。WebAssembly 版には WASI Preview 1 対応のホストが必要です。

## 品質保証

コンパイラは Noma 製、バイトコード VM は C 製です。AI に理由を尋ねたら、チケットが発行されました。

```powershell
.\noma.exe run tests/core.noma
powershell.exe -NoProfile -File tests/test.ps1
```

> AI も間違えます。朗報です。今度の間違いには再現性があります。

[No Manual Authoring](reference.md) · [compiler.noma](../src/compiler.noma) · [hello.noma](../examples/hello.noma) · [ライセンス · MITNC-1.1](../LICENSE)
