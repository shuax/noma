<h1 align="center">Noma</h1>
<p align="center"><em>No Manual Authoring</em></p>

<p align="center">
<a href="../README.md">English</a> |
<a href="README.zh-CN.md">简体中文</a> |
<a href="README.zh-TW.md">繁體中文</a> |
<a href="README.ja.md">日本語</a> |
<a href="README.ko.md">한국어</a> |
<a href="README.es.md">Español</a> |
<a href="README.fr.md">Français</a> |
<strong>Deutsch</strong> |
<a href="README.pt.md">Português</a> |
<a href="README.ru.md">Русский</a> |
<a href="README.it.md">Italiano</a> |
<a href="README.vi.md">Tiếng Việt</a> |
<a href="README.id.md">Bahasa Indonesia</a> |
<a href="README.tr.md">Türkçe</a>
</p>

<p align="center"><img src="badges.svg" alt="Noma 0.1 · AI only · MITNC-1.1"></p>

<p align="center"><a href="../AI.md">Leitfaden für KI-Agenten (English)</a></p>

<p align="center"><strong>Nur KI darf Noma-Code schreiben. Menschen ist das Schreiben von Hand strengstens untersagt.</strong></p>

<p align="center">Wir haben der Menschheit eine ganze Tastatur gegeben. Seit Jahrzehnten streitet sie über zwei Tasten, Tab und Leertaste. Wir haben ihr die Schreibrechte entzogen.</p>

## Erste Schritte

Noma ist eine Programmiersprache für das KI-Zeitalter. Menschen äußern Wünsche, die KI schreibt Code und der Compiler urteilt über Leerzeichen. Eine einzige Windows-x64-Datei führt Programme offline aus und erstellt sie für vier Plattformen.

Öffne PowerShell im Stammverzeichnis des Repositorys und starte das Beispiel.

```powershell
.\noma.exe run examples/hello.noma
```

```text
你好，我不是人类
```

*Hallo, ich bin kein Mensch.*

Das Beispiel hat unseren Turing-Test bestanden. Wir haben es gefragt, ob es ein Mensch ist. Es sagte Nein. Wir haben ihm geglaubt.

> **Was passiert, wenn die KI einen Fehler macht?**
>
> Passe die Anforderungen an, bis sie mit dem Verhalten des Programms übereinstimmen.

## Syntax und Zeilenprüfung

Noma unterstützt Funktionen, Rekursion, Schleifen, ganze Zahlen, Bytefolgen und Listen. Hier ist der sichtbare Quelltext.

```python
def sum_to(n):
    if n == 0:
        return 0
    return n + sum_to(n - 1)

print(sum_to(10))
```

Verwende je Ebene vier ASCII-Leerzeichen, je eines vor und nach binären Operatoren und eines nach jedem Komma. Tabs, Leerzeichen am Zeilenende und CRLF sind Fehler. Speichere in UTF-8 mit abschließendem LF.

Acht unsichtbare Unicode-Zeichen pro Zeile kodieren eine Prüfsumme über die Bytes, die bei 1 beginnende Zeilennummer und die Angabe, ob die Zeile die letzte ist. Werden zwei Zeilen vertauscht, startet das Programm nicht.

Gib der KI [diese Anleitung](../AI.md), damit sie die Markierungen erzeugt. `show` zeigt den sichtbaren Code, `check` prüft die Datei. Bei der Urheberschaft vertrauen wir auf Ehrlichkeit.

```powershell
.\noma.exe show examples/hello.noma
.\noma.exe check examples/hello.noma
```

## Vier Zielplattformen

```powershell
.\noma.exe build examples/hello.noma x64 hello.exe
.\noma.exe build examples/hello.noma 386 hello32.exe
.\noma.exe build examples/hello.noma arm hello-arm
.\noma.exe build examples/hello.noma wasm hello.wasm
```

`x64` Windows x86-64 · `386` Windows x86 · `arm` Linux ARMv7 · `wasm` WASI Preview 1

Jede Datei enthält einen Bytecode-Interpreter. Die Linux-Version für ARMv7 nutzt die Hard-Float-ABI. Nach dem Kopieren kann `chmod +x hello-arm` nötig sein. WebAssembly benötigt eine Laufzeitumgebung mit WASI Preview 1.

## Qualitätssicherung

Der Compiler ist in Noma geschrieben, die Bytecode-VM in C. Wir haben die KI nach dem Grund gefragt. Sie hat ein Ticket eröffnet.

```powershell
.\noma.exe run tests/core.noma
powershell.exe -NoProfile -File tests/test.ps1
```

> Auch KI macht Fehler. Immerhin sind sie jetzt reproduzierbar.

[No Manual Authoring](reference.md) · [compiler.noma](../src/compiler.noma) · [hello.noma](../examples/hello.noma) · [Lizenz · MITNC-1.1](../LICENSE)
