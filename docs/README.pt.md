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
<strong>Português</strong> |
<a href="README.ru.md">Русский</a> |
<a href="README.it.md">Italiano</a> |
<a href="README.vi.md">Tiếng Việt</a> |
<a href="README.id.md">Bahasa Indonesia</a> |
<a href="README.tr.md">Türkçe</a>
</p>

<p align="center"><img src="badges.svg" alt="Noma 0.1 · AI only · MITNC-1.1"></p>

<p align="center"><a href="../AI.md">Guia para agentes de IA (English)</a></p>

<p align="center"><strong>Somente a IA pode escrever código Noma. É expressamente proibido que humanos o escrevam à mão.</strong></p>

<p align="center">Demos um teclado inteiro à humanidade. Ela passou décadas discutindo se devia usar Tab ou espaço. Revogamos a permissão de escrita.</p>

## Primeiros passos

Noma é uma linguagem para a era da IA. Humanos fazem pedidos, a IA escreve código e o compilador julga os espaços. Um executável para Windows x64 roda programas e compila para quatro plataformas sem internet.

Abra o PowerShell na raiz do repositório e execute o exemplo.

```powershell
.\noma.exe run examples/hello.noma
```

```text
你好，我不是人类
```

*Olá, não sou humano.*

O exemplo passou no nosso teste de Turing. Perguntamos se era humano. Disse que não. Acreditamos.

> **E se a IA errar?**
>
> Altere os requisitos até que correspondam ao comportamento do programa.

## Sintaxe e verificação das linhas

Noma aceita funções, recursão, laços, inteiros, sequências de bytes e listas. Veja a parte visível do código.

```python
def sum_to(n):
    if n == 0:
        return 0
    return n + sum_to(n - 1)

print(sum_to(10))
```

Use quatro espaços ASCII por nível, um de cada lado dos operadores binários e um após cada vírgula. Tabulações, espaços no fim da linha e CRLF geram erros. Salve em UTF-8 com um LF final.

Oito caracteres Unicode invisíveis por linha codificam uma soma de verificação que inclui os bytes, o número da linha a partir de 1 e a indicação de última linha. Trocar duas linhas impede a execução.

Passe [estas instruções](../AI.md) à IA para gerar as marcas. `show` exibe o código visível e `check` verifica o arquivo. Quanto à autoria, confiamos na honestidade de todos.

```powershell
.\noma.exe show examples/hello.noma
.\noma.exe check examples/hello.noma
```

## Compilar para quatro plataformas

```powershell
.\noma.exe build examples/hello.noma x64 hello.exe
.\noma.exe build examples/hello.noma 386 hello32.exe
.\noma.exe build examples/hello.noma arm hello-arm
.\noma.exe build examples/hello.noma wasm hello.wasm
```

`x64` Windows x86-64 · `386` Windows x86 · `arm` Linux ARMv7 · `wasm` WASI Preview 1

Cada arquivo inclui um interpretador de bytecode. A versão Linux ARMv7 usa a ABI hard-float. Após copiar, talvez seja preciso executar `chmod +x hello-arm`. WebAssembly requer um ambiente WASI Preview 1.

## Garantia de qualidade

O compilador foi escrito em Noma e a máquina virtual em C. Perguntamos à IA o motivo. Ela abriu um chamado.

```powershell
.\noma.exe run tests/core.noma
powershell.exe -NoProfile -File tests/test.ps1
```

> A IA também erra. Pelo menos agora os erros são reproduzíveis.

[No Manual Authoring](reference.md) · [compiler.noma](../src/compiler.noma) · [hello.noma](../examples/hello.noma) · [Licença · MITNC-1.1](../LICENSE)
