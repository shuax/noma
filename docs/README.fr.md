<h1 align="center">Noma</h1>
<p align="center"><em>No Manual Authoring</em></p>

<p align="center">
<a href="../README.md">English</a> |
<a href="README.zh-CN.md">简体中文</a> |
<a href="README.zh-TW.md">繁體中文</a> |
<a href="README.ja.md">日本語</a> |
<a href="README.ko.md">한국어</a> |
<a href="README.es.md">Español</a> |
<strong>Français</strong> |
<a href="README.de.md">Deutsch</a> |
<a href="README.pt.md">Português</a> |
<a href="README.ru.md">Русский</a> |
<a href="README.it.md">Italiano</a> |
<a href="README.vi.md">Tiếng Việt</a> |
<a href="README.id.md">Bahasa Indonesia</a> |
<a href="README.tr.md">Türkçe</a>
</p>

<p align="center"><img src="badges.svg" alt="Noma 0.1 · AI only · MITNC-1.1"></p>

<p align="center"><a href="../AI.md">Guide pour les agents IA (English)</a></p>

<p align="center"><strong>Seule l’IA peut écrire du code Noma. La rédaction manuelle est formellement interdite aux humains.</strong></p>

<p align="center">On a confié un clavier entier aux humains. Ils ont passé des décennies à débattre de deux touches, Tab et Espace. Nous leur avons retiré les droits d’écriture.</p>

## Prise en main

Noma est un langage pour l’ère de l’IA. Les humains expriment leurs besoins, l’IA écrit le code et le compilateur juge les espaces. Un seul exécutable Windows x64 suffit pour exécuter et compiler hors ligne pour quatre cibles.

À la racine du dépôt, lancez l’exemple dans PowerShell.

```powershell
.\noma.exe run examples/hello.noma
```

```text
你好，我不是人类
```

*Bonjour, je ne suis pas humain.*

L’exemple a réussi notre test de Turing. On lui a demandé s’il était humain. Il a dit non. On l’a cru.

> **Et si l’IA se trompe ?**
>
> Modifiez le cahier des charges jusqu’à ce qu’il corresponde au comportement du programme.

## Syntaxe et contrôle des lignes

Noma gère les fonctions, la récursivité, les boucles, les entiers, les chaînes d’octets et les listes. Voici le code visible.

```python
def sum_to(n):
    if n == 0:
        return 0
    return n + sum_to(n - 1)

print(sum_to(10))
```

Utilisez quatre espaces ASCII par niveau, une espace de chaque côté des opérateurs binaires et une après chaque virgule. Les tabulations, les espaces en fin de ligne et CRLF sont interdits. Enregistrez en UTF-8 avec un LF final.

Huit caractères Unicode invisibles par ligne codent une somme de contrôle qui couvre les octets, le numéro de ligne à partir de 1 et la position en fin de fichier. Inverser deux lignes bloque l’exécution.

Confiez [ces consignes](../AI.md) à l’IA pour générer les marques. `show` affiche le code visible et `check` vérifie le fichier. Pour l’identité de l’auteur, on compte sur votre bonne foi.

```powershell
.\noma.exe show examples/hello.noma
.\noma.exe check examples/hello.noma
```

## Compiler pour quatre cibles

```powershell
.\noma.exe build examples/hello.noma x64 hello.exe
.\noma.exe build examples/hello.noma 386 hello32.exe
.\noma.exe build examples/hello.noma arm hello-arm
.\noma.exe build examples/hello.noma wasm hello.wasm
```

`x64` Windows x86-64 · `386` Windows x86 · `arm` Linux ARMv7 · `wasm` WASI Preview 1

Chaque fichier embarque un interpréteur de bytecode. La version Linux ARMv7 utilise l’ABI hard-float. Après le transfert, lancez `chmod +x hello-arm` si nécessaire. WebAssembly requiert un hôte WASI Preview 1.

## Assurance qualité

Le compilateur est écrit en Noma et la machine virtuelle en C. On a demandé pourquoi à l’IA. Elle a ouvert un ticket.

```powershell
.\noma.exe run tests/core.noma
powershell.exe -NoProfile -File tests/test.ps1
```

> L’IA aussi se trompe. Au moins, maintenant, les erreurs sont reproductibles.

[No Manual Authoring](reference.md) · [compiler.noma](../src/compiler.noma) · [hello.noma](../examples/hello.noma) · [Licence · MITNC-1.1](../LICENSE)
