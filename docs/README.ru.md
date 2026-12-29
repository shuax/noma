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
<strong>Русский</strong> |
<a href="README.it.md">Italiano</a> |
<a href="README.vi.md">Tiếng Việt</a> |
<a href="README.id.md">Bahasa Indonesia</a> |
<a href="README.tr.md">Türkçe</a>
</p>

<p align="center"><img src="badges.svg" alt="Noma 0.1 · AI only · MITNC-1.1"></p>

<p align="center"><a href="../AI.md">Руководство для ИИ-агентов (English)</a></p>

<p align="center"><strong>Код на Noma разрешено писать только ИИ. Людям писать его вручную строго запрещено.</strong></p>

<p align="center">Мы выдали человечеству целую клавиатуру. Несколько десятилетий ушло на спор о двух клавишах, Tab и пробеле. Права на запись пришлось отозвать.</p>

## Быстрый старт

Noma — язык программирования эпохи ИИ. Люди формулируют пожелания, ИИ пишет код, а компилятор судит пробелы. Один файл для Windows x64 запускает программы и собирает их для четырёх платформ без интернета.

Откройте PowerShell в корне репозитория и запустите пример.

```powershell
.\noma.exe run examples/hello.noma
```

```text
你好，我不是人类
```

*Привет, я не человек.*

Пример прошёл наш тест Тьюринга. Мы спросили, человек ли он. Он сказал, что нет. Мы поверили.

> **А если ИИ ошибётся?**
>
> Исправляйте техническое задание, пока оно не совпадёт с поведением программы.

## Синтаксис и проверка строк

Noma поддерживает функции, рекурсию, циклы, целые числа, байтовые строки и списки. Ниже показана видимая часть кода.

```python
def sum_to(n):
    if n == 0:
        return 0
    return n + sum_to(n - 1)

print(sum_to(10))
```

На каждом уровне отступа нужны четыре пробела ASCII, с обеих сторон бинарного оператора и после запятой — по одному. Табуляция, пробелы в конце строк и CRLF вызывают ошибку. Сохраняйте файл в UTF-8 с завершающим LF.

Восемь невидимых символов Unicode в конце каждой строки кодируют контрольную сумму. Она учитывает байты строки, её номер начиная с 1 и признак последней строки. Если поменять две строки местами, программа не запустится.

Передайте ИИ [эту инструкцию](../AI.md), чтобы он добавил метки. Команда `show` показывает видимый код, а `check` проверяет файл. В вопросе авторства мы полагаемся на честность.

```powershell
.\noma.exe show examples/hello.noma
.\noma.exe check examples/hello.noma
```

## Сборка для четырёх платформ

```powershell
.\noma.exe build examples/hello.noma x64 hello.exe
.\noma.exe build examples/hello.noma 386 hello32.exe
.\noma.exe build examples/hello.noma arm hello-arm
.\noma.exe build examples/hello.noma wasm hello.wasm
```

`x64` Windows x86-64 · `386` Windows x86 · `arm` Linux ARMv7 · `wasm` WASI Preview 1

В каждый файл встроен интерпретатор байт-кода. Сборка для Linux ARMv7 использует ABI hard-float. После копирования может понадобиться `chmod +x hello-arm`. Для WebAssembly нужна среда с поддержкой WASI Preview 1.

## Контроль качества

Компилятор написан на Noma, а виртуальная машина — на C. Мы спросили у ИИ почему. Он завёл тикет.

```powershell
.\noma.exe run tests/core.noma
powershell.exe -NoProfile -File tests/test.ps1
```

> ИИ тоже ошибается. Зато теперь ошибки воспроизводимы.

[No Manual Authoring](reference.md) · [compiler.noma](../src/compiler.noma) · [hello.noma](../examples/hello.noma) · [Лицензия · MITNC-1.1](../LICENSE)
