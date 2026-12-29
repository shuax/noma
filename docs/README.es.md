<h1 align="center">Noma</h1>
<p align="center"><em>No Manual Authoring</em></p>

<p align="center">
<a href="../README.md">English</a> |
<a href="README.zh-CN.md">简体中文</a> |
<a href="README.zh-TW.md">繁體中文</a> |
<a href="README.ja.md">日本語</a> |
<a href="README.ko.md">한국어</a> |
<strong>Español</strong> |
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

<p align="center"><a href="../AI.md">Guía para agentes de IA (English)</a></p>

<p align="center"><strong>Solo la IA puede escribir código Noma. Queda terminantemente prohibido que lo escriban humanos.</strong></p>

<p align="center">Le dimos a la humanidad un teclado entero. Lleva décadas discutiendo si pulsar el tabulador o la barra espaciadora. Hemos retirado el permiso de escritura.</p>

## Primeros pasos

Noma es un lenguaje para la era de la IA. La gente pide, la IA programa y el compilador juzga los espacios. Un ejecutable de Windows x64 permite ejecutar programas y compilar para cuatro plataformas sin conexión.

Abre PowerShell en la raíz del repositorio y ejecuta el ejemplo.

```powershell
.\noma.exe run examples/hello.noma
```

```text
你好，我不是人类
```

*Hola, no soy humano.*

El ejemplo superó nuestro test de Turing. Le preguntamos si era humano, dijo que no y le creímos.

> **¿Y si la IA se equivoca?**
>
> Modifica los requisitos hasta que coincidan con lo que hace el programa.

## Sintaxis y verificación de líneas

Noma admite funciones, recursión, bucles, enteros, cadenas de bytes y listas. Este es el código visible.

```python
def sum_to(n):
    if n == 0:
        return 0
    return n + sum_to(n - 1)

print(sum_to(10))
```

Usa cuatro espacios ASCII por nivel, uno a cada lado de los operadores binarios y uno tras cada coma. No se admiten tabuladores, espacios finales ni CRLF. Guarda en UTF-8 y termina con LF.

Ocho caracteres Unicode invisibles por línea codifican una suma de comprobación de sus bytes, su número desde 1 y su condición de última línea. Intercambiar dos líneas impide la ejecución.

Dale [estas instrucciones](../AI.md) a la IA para que genere las marcas. `show` muestra el código visible y `check` comprueba el archivo. Confiamos en la honestidad de los humanos para declarar la autoría.

```powershell
.\noma.exe show examples/hello.noma
.\noma.exe check examples/hello.noma
```

## Compilar para cuatro plataformas

```powershell
.\noma.exe build examples/hello.noma x64 hello.exe
.\noma.exe build examples/hello.noma 386 hello32.exe
.\noma.exe build examples/hello.noma arm hello-arm
.\noma.exe build examples/hello.noma wasm hello.wasm
```

`x64` Windows x86-64 · `386` Windows x86 · `arm` Linux ARMv7 · `wasm` WASI Preview 1

Cada archivo incluye un intérprete de bytecode. La versión para Linux ARMv7 usa la ABI hard-float. Tras copiarla, quizá necesites `chmod +x hello-arm`. WebAssembly requiere un entorno WASI Preview 1.

## Control de calidad

El compilador está escrito en Noma y la máquina virtual de bytecode en C. Le preguntamos por qué a la IA. Abrió un ticket.

```powershell
.\noma.exe run tests/core.noma
powershell.exe -NoProfile -File tests/test.ps1
```

> La IA también se equivoca. Al menos ahora los errores son reproducibles.

[No Manual Authoring](reference.md) · [compiler.noma](../src/compiler.noma) · [hello.noma](../examples/hello.noma) · [Licencia · MITNC-1.1](../LICENSE)
