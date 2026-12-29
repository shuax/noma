<h1 align="center">Noma</h1>
<p align="center"><em>No Manual Authoring</em></p>

<p align="center">
<a href="../README.md">English</a> |
<a href="README.zh-CN.md">简体中文</a> |
<strong>繁體中文</strong> |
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

<p align="center"><a href="../AI.md">給 AI 的提示詞 (English)</a></p>

<p align="center"><strong>只有 AI 可以撰寫 Noma 程式碼，嚴禁人類手寫。</strong></p>

<p align="center">我們給了人類一整副鍵盤。幾十年過去了，他們還在爭論該按 Tab 還是空白鍵。經過審慎評估，我們決定收回人類的寫入權限。</p>

## 快速入門

Noma 是為 AI 時代設計的程式語言。人類提需求，AI 寫程式，編譯器負責審判空格。一個 Windows x64 執行檔就能離線執行程式，並為四種平台編譯。

在專案根目錄開啟 PowerShell，執行隨附的範例。

```powershell
.\noma.exe run examples/hello.noma
```

```text
你好，我不是人类
```

*你好，我不是人類。*

範例通過了圖靈測試。我們問它是不是人類，它說不是。我們信了。

> **萬一 AI 寫錯了怎麼辦？**
>
> 請修改您的需求，直到與程式的實際行為一致。

## 語法與行尾檢查

Noma 支援函式、遞迴、迴圈、整數、位元組字串與串列。下方顯示原始碼的可見部分。

```python
def sum_to(n):
    if n == 0:
        return 0
    return n + sum_to(n - 1)

print(sum_to(10))
```

每層縮排恰好使用四個 ASCII 空格。二元運算子兩側各留一個空格，逗號後留一個空格。Tab、行尾空格和 CRLF 都會造成錯誤。請使用 UTF-8 編碼，並以 LF 結尾。

檢查碼涵蓋該行的 UTF-8 原始位元組、從 1 開始的行號，以及該行是否為最後一行。即使連同標記一起對調兩行，程式也會拒絕執行。每行末尾以八個不可見的 Unicode 字元儲存檢查碼。

把[這段提示詞](../AI.md)交給 AI，讓它在產生檔案時加入每行標記。`show` 顯示可見的原始碼，`check` 檢查檔案。檢查碼能偵測變更，禁止人類手寫則靠自律。

```powershell
.\noma.exe show examples/hello.noma
.\noma.exe check examples/hello.noma
```

## 編譯至四種目標平台

```powershell
.\noma.exe build examples/hello.noma x64 hello.exe
.\noma.exe build examples/hello.noma 386 hello32.exe
.\noma.exe build examples/hello.noma arm hello-arm
.\noma.exe build examples/hello.noma wasm hello.wasm
```

`x64` Windows x86-64 · `386` Windows x86 · `arm` Linux ARMv7 · `wasm` WASI Preview 1

每個檔案都內含位元組碼直譯器。ARM 版本適用於採用硬體浮點 ABI 的 Linux ARMv7，複製後可能需要執行 `chmod +x hello-arm`。WebAssembly 版本需要支援 WASI Preview 1 的執行環境。

## 品質保證

編譯器以 Noma 撰寫，位元組碼虛擬機器以 C 撰寫。我們請 AI 解釋這個安排，它開了一張工單。

```powershell
.\noma.exe run tests/core.noma
powershell.exe -NoProfile -File tests/test.ps1
```

> AI 當然也會犯錯。好消息是，現在錯誤可以穩定重現了。

[No Manual Authoring](reference.md) · [compiler.noma](../src/compiler.noma) · [hello.noma](../examples/hello.noma) · [授權條款 · MITNC-1.1](../LICENSE)
