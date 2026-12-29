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
<a href="README.it.md">Italiano</a> |
<strong>Tiếng Việt</strong> |
<a href="README.id.md">Bahasa Indonesia</a> |
<a href="README.tr.md">Türkçe</a>
</p>

<p align="center"><img src="badges.svg" alt="Noma 0.1 · AI only · MITNC-1.1"></p>

<p align="center"><a href="../AI.md">Hướng dẫn cho tác nhân AI (English)</a></p>

<p align="center"><strong>Chỉ AI mới được viết mã Noma. Nghiêm cấm con người tự tay viết mã.</strong></p>

<p align="center">Chúng tôi đã trao cho loài người cả một bàn phím. Họ dành hàng chục năm để tranh cãi nên nhấn Tab hay phím cách. Chúng tôi đành thu hồi quyền ghi.</p>

## Bắt đầu

Noma là ngôn ngữ lập trình thời AI. Con người nêu yêu cầu, AI viết mã và trình biên dịch phán xét từng dấu cách. Một tệp Windows x64 có thể chạy chương trình và biên dịch cho bốn nền tảng khi ngoại tuyến.

Mở PowerShell tại thư mục gốc của kho mã và chạy ví dụ.

```powershell
.\noma.exe run examples/hello.noma
```

```text
你好，我不是人类
```

*Xin chào, tôi không phải con người.*

Chương trình mẫu đã vượt qua bài kiểm tra Turing của chúng tôi. Chúng tôi hỏi nó có phải người không. Nó bảo không. Chúng tôi tin.

> **Nếu AI viết sai thì sao?**
>
> Hãy sửa yêu cầu cho đến khi khớp với những gì chương trình thực sự làm.

## Cú pháp và kiểm tra từng dòng

Noma hỗ trợ hàm, đệ quy, vòng lặp, số nguyên, chuỗi byte và danh sách. Dưới đây là phần mã nhìn thấy được.

```python
def sum_to(n):
    if n == 0:
        return 0
    return n + sum_to(n - 1)

print(sum_to(10))
```

Mỗi cấp thụt lề dùng đúng bốn dấu cách ASCII. Đặt một dấu cách ở mỗi bên toán tử hai ngôi và sau dấu phẩy. Tab, dấu cách cuối dòng và CRLF đều gây lỗi. Lưu tệp ở dạng UTF-8 và kết thúc bằng LF.

Tám ký tự Unicode vô hình cuối mỗi dòng lưu giá trị kiểm tra tính từ các byte của dòng, số dòng bắt đầu từ 1 và cờ đánh dấu dòng cuối. Đổi chỗ hai dòng sẽ khiến chương trình không chạy.

Đưa [hướng dẫn này](../AI.md) cho AI để tạo dấu cuối dòng. `show` hiển thị phần mã nhìn thấy được và `check` kiểm tra tệp. Về tác giả, chúng tôi tin vào sự trung thực của bạn.

```powershell
.\noma.exe show examples/hello.noma
.\noma.exe check examples/hello.noma
```

## Biên dịch cho bốn nền tảng

```powershell
.\noma.exe build examples/hello.noma x64 hello.exe
.\noma.exe build examples/hello.noma 386 hello32.exe
.\noma.exe build examples/hello.noma arm hello-arm
.\noma.exe build examples/hello.noma wasm hello.wasm
```

`x64` Windows x86-64 · `386` Windows x86 · `arm` Linux ARMv7 · `wasm` WASI Preview 1

Mỗi tệp đều tích hợp trình thông dịch mã byte. Bản Linux ARMv7 dùng ABI hard-float. Sau khi sao chép, bạn có thể cần chạy `chmod +x hello-arm`. WebAssembly cần môi trường hỗ trợ WASI Preview 1.

## Đảm bảo chất lượng

Trình biên dịch viết bằng Noma, máy ảo viết bằng C. Chúng tôi hỏi AI vì sao. Nó tạo một phiếu hỗ trợ.

```powershell
.\noma.exe run tests/core.noma
powershell.exe -NoProfile -File tests/test.ps1
```

> AI cũng mắc lỗi. Ít nhất giờ đây chúng ta có thể tái hiện lỗi.

[No Manual Authoring](reference.md) · [compiler.noma](../src/compiler.noma) · [hello.noma](../examples/hello.noma) · [Giấy phép · MITNC-1.1](../LICENSE)
