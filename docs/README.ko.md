<h1 align="center">Noma</h1>
<p align="center"><em>No Manual Authoring</em></p>

<p align="center">
<a href="../README.md">English</a> |
<a href="README.zh-CN.md">简体中文</a> |
<a href="README.zh-TW.md">繁體中文</a> |
<a href="README.ja.md">日本語</a> |
<strong>한국어</strong> |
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

<p align="center"><a href="../AI.md">AI 에이전트 가이드 (English)</a></p>

<p align="center"><strong>Noma 코드는 AI만 작성할 수 있습니다. 사람의 직접 작성은 엄격히 금지합니다.</strong></p>

<p align="center">인류에게 키보드를 통째로 줬습니다. 그런데 수십 년째 Tab과 스페이스바 중 뭘 누를지 싸우고 있습니다. 심사숙고 끝에 쓰기 권한을 회수했습니다.</p>

## 시작하기

Noma는 AI 시대를 위한 프로그래밍 언어입니다. 사람은 요구사항을 말하고 AI는 코드를 작성하며 컴파일러는 공백을 심판합니다. Windows x64 실행 파일 하나로 오프라인 실행과 네 가지 대상 빌드가 가능합니다.

저장소 루트에서 PowerShell을 열고 예제를 실행하세요.

```powershell
.\noma.exe run examples/hello.noma
```

```text
你好，我不是人类
```

*안녕하세요, 저는 사람이 아닙니다.*

예제는 튜링 테스트를 통과했습니다. 사람이냐고 물었더니 아니라고 하길래 믿었습니다.

> **AI가 잘못 작성하면 어떻게 하나요?**
>
> 프로그램의 실제 동작과 일치할 때까지 요구사항을 수정하세요.

## 문법과 줄 끝 검사

함수, 재귀, 반복문, 정수, 바이트 문자열과 리스트를 지원합니다. 아래 예제는 소스에서 눈에 보이는 부분만 보여 줍니다.

```python
def sum_to(n):
    if n == 0:
        return 0
    return n + sum_to(n - 1)

print(sum_to(10))
```

들여쓰기는 단계마다 ASCII 공백 네 칸을 사용합니다. 이항 연산자 양쪽과 쉼표 뒤에 공백을 한 칸씩 둡니다. 탭, 줄 끝 공백, CRLF는 오류입니다. UTF-8로 저장하고 마지막 줄도 LF로 끝내세요.

체크섬에는 각 줄의 UTF-8 바이트, 1부터 시작하는 줄 번호, 마지막 줄 여부가 반영됩니다. 표시까지 함께 두 줄을 맞바꿔도 실행이 거부됩니다. 각 줄 끝에 보이지 않는 유니코드 문자 여덟 개로 체크섬을 기록합니다.

AI에 [지침](../AI.md)을 주고 줄 끝 표시까지 생성하게 하세요. `show`는 보이는 소스를 출력하고 `check`는 파일을 검사합니다. 작성자 확인은 양심에 맡깁니다.

```powershell
.\noma.exe show examples/hello.noma
.\noma.exe check examples/hello.noma
```

## 네 가지 대상용 빌드

```powershell
.\noma.exe build examples/hello.noma x64 hello.exe
.\noma.exe build examples/hello.noma 386 hello32.exe
.\noma.exe build examples/hello.noma arm hello-arm
.\noma.exe build examples/hello.noma wasm hello.wasm
```

`x64` Windows x86-64 · `386` Windows x86 · `arm` Linux ARMv7 · `wasm` WASI Preview 1

각 파일에는 바이트코드 인터프리터가 포함됩니다. ARM 버전은 하드 플로트 ABI를 사용하는 Linux ARMv7용입니다. 복사한 뒤 `chmod +x hello-arm` 명령이 필요할 수 있습니다. WebAssembly 버전은 WASI Preview 1을 지원하는 호스트에서 실행합니다.

## 품질 보증

컴파일러는 Noma로, 바이트코드 가상 머신은 C로 작성했습니다. AI에 이유를 묻자 지원 요청을 접수했습니다.

```powershell
.\noma.exe run tests/core.noma
powershell.exe -NoProfile -File tests/test.ps1
```

> AI도 실수합니다. 좋은 소식은 이제 그 실수를 재현할 수 있다는 겁니다.

[No Manual Authoring](reference.md) · [compiler.noma](../src/compiler.noma) · [hello.noma](../examples/hello.noma) · [라이선스 · MITNC-1.1](../LICENSE)
