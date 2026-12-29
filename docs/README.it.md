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
<a href="README.de.md">Deutsch</a> |
<a href="README.pt.md">Português</a> |
<a href="README.ru.md">Русский</a> |
<strong>Italiano</strong> |
<a href="README.vi.md">Tiếng Việt</a> |
<a href="README.id.md">Bahasa Indonesia</a> |
<a href="README.tr.md">Türkçe</a>
</p>

<p align="center"><img src="badges.svg" alt="Noma 0.1 · AI only · MITNC-1.1"></p>

<p align="center"><a href="../AI.md">Guida per agenti IA (English)</a></p>

<p align="center"><strong>Solo l’IA può scrivere codice Noma. Agli esseri umani è severamente vietato scriverlo a mano.</strong></p>

<p align="center">Abbiamo dato all’umanità una tastiera intera. Ha passato decenni a discutere di due tasti, Tab e spazio. Le abbiamo revocato i permessi di scrittura.</p>

## Primi passi

Noma è un linguaggio per l’era dell’IA. Gli umani chiedono, l’IA scrive il codice e il compilatore giudica gli spazi. Un eseguibile Windows x64 esegue programmi e compila per quattro piattaforme offline.

Apri PowerShell nella radice del repository ed esegui l’esempio.

```powershell
.\noma.exe run examples/hello.noma
```

```text
你好，我不是人类
```

*Ciao, non sono umano.*

L’esempio ha superato il nostro test di Turing. Gli abbiamo chiesto se fosse umano. Ha detto di no. Gli abbiamo creduto.

> **E se l’IA sbaglia?**
>
> Modifica i requisiti finché non coincidono con il comportamento del programma.

## Sintassi e verifica delle righe

Noma supporta funzioni, ricorsione, cicli, interi, stringhe di byte e liste. Ecco la parte visibile del codice.

```python
def sum_to(n):
    if n == 0:
        return 0
    return n + sum_to(n - 1)

print(sum_to(10))
```

Usa quattro spazi ASCII per livello, uno per lato degli operatori binari e uno dopo ogni virgola. Tabulazioni, spazi a fine riga e CRLF causano un errore. Salva in UTF-8 con un LF finale.

Otto caratteri Unicode invisibili per riga codificano una somma di controllo che include i byte, il numero di riga a partire da 1 e l’indicazione di ultima riga. Scambiare due righe blocca l’esecuzione.

Passa [queste istruzioni](../AI.md) all’IA per generare i marcatori. `show` mostra il codice visibile e `check` verifica il file. Sull’identità dell’autore ci fidiamo della vostra parola.

```powershell
.\noma.exe show examples/hello.noma
.\noma.exe check examples/hello.noma
```

## Compilare per quattro piattaforme

```powershell
.\noma.exe build examples/hello.noma x64 hello.exe
.\noma.exe build examples/hello.noma 386 hello32.exe
.\noma.exe build examples/hello.noma arm hello-arm
.\noma.exe build examples/hello.noma wasm hello.wasm
```

`x64` Windows x86-64 · `386` Windows x86 · `arm` Linux ARMv7 · `wasm` WASI Preview 1

Ogni file include un interprete di bytecode. La versione Linux ARMv7 usa l’ABI hard-float. Dopo la copia potrebbe servire `chmod +x hello-arm`. WebAssembly richiede un ambiente WASI Preview 1.

## Controllo qualità

Il compilatore è scritto in Noma e la macchina virtuale in C. Abbiamo chiesto il motivo all’IA. Ha aperto un ticket.

```powershell
.\noma.exe run tests/core.noma
powershell.exe -NoProfile -File tests/test.ps1
```

> Anche l’IA sbaglia. Almeno ora gli errori sono riproducibili.

[No Manual Authoring](reference.md) · [compiler.noma](../src/compiler.noma) · [hello.noma](../examples/hello.noma) · [Licenza · MITNC-1.1](../LICENSE)
