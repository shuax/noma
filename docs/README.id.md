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
<a href="README.vi.md">Tiếng Việt</a> |
<strong>Bahasa Indonesia</strong> |
<a href="README.tr.md">Türkçe</a>
</p>

<p align="center"><img src="badges.svg" alt="Noma 0.1 · AI only · MITNC-1.1"></p>

<p align="center"><a href="../AI.md">Panduan untuk agen AI (English)</a></p>

<p align="center"><strong>Hanya AI yang boleh menulis kode Noma. Manusia dilarang keras menulisnya sendiri.</strong></p>

<p align="center">Kami memberi manusia satu papan ketik lengkap. Mereka menghabiskan puluhan tahun memperdebatkan dua tombol, Tab dan spasi. Kami pun mencabut hak tulis mereka.</p>

## Memulai

Noma adalah bahasa pemrograman untuk era AI. Manusia mengajukan permintaan, AI menulis kode, dan kompiler mengadili spasi. Satu berkas Windows x64 menjalankan program dan mengompilasi untuk empat platform secara luring.

Buka PowerShell di direktori utama repositori dan jalankan contoh berikut.

```powershell
.\noma.exe run examples/hello.noma
```

```text
你好，我不是人类
```

*Halo, saya bukan manusia.*

Contoh ini lulus uji Turing kami. Kami bertanya apakah ia manusia. Katanya tidak. Kami percaya.

> **Bagaimana jika AI salah?**
>
> Ubah persyaratan Anda sampai sesuai dengan perilaku program.

## Sintaks dan pemeriksaan baris

Noma mendukung fungsi, rekursi, perulangan, bilangan bulat, string bita, dan daftar. Berikut bagian kode yang terlihat.

```python
def sum_to(n):
    if n == 0:
        return 0
    return n + sum_to(n - 1)

print(sum_to(10))
```

Gunakan tepat empat spasi ASCII per tingkat indentasi, satu spasi di setiap sisi operator biner dan satu setelah koma. Tab, spasi di akhir baris, dan CRLF memicu galat. Simpan dalam UTF-8 dan akhiri dengan LF.

Delapan karakter Unicode tak terlihat di akhir setiap baris menyimpan nilai pemeriksaan berdasarkan bita baris, nomor baris mulai dari 1, dan penanda baris terakhir. Menukar dua baris membuat program gagal dijalankan.

Berikan [petunjuk ini](../AI.md) kepada AI agar menghasilkan penanda. `show` menampilkan kode yang terlihat dan `check` memeriksa berkas. Soal siapa penulisnya, kami percaya pada kejujuran Anda.

```powershell
.\noma.exe show examples/hello.noma
.\noma.exe check examples/hello.noma
```

## Kompilasi untuk empat platform

```powershell
.\noma.exe build examples/hello.noma x64 hello.exe
.\noma.exe build examples/hello.noma 386 hello32.exe
.\noma.exe build examples/hello.noma arm hello-arm
.\noma.exe build examples/hello.noma wasm hello.wasm
```

`x64` Windows x86-64 · `386` Windows x86 · `arm` Linux ARMv7 · `wasm` WASI Preview 1

Setiap berkas menyertakan penerjemah bytecode. Versi Linux ARMv7 memakai ABI hard-float. Setelah menyalin berkas, Anda mungkin perlu menjalankan `chmod +x hello-arm`. WebAssembly memerlukan lingkungan yang mendukung WASI Preview 1.

## Jaminan mutu

Kompiler ditulis dalam Noma dan mesin virtual dalam C. Kami bertanya kepada AI mengapa demikian. AI membuka tiket dukungan.

```powershell
.\noma.exe run tests/core.noma
powershell.exe -NoProfile -File tests/test.ps1
```

> AI juga bisa salah. Setidaknya sekarang kesalahannya bisa direproduksi.

[No Manual Authoring](reference.md) · [compiler.noma](../src/compiler.noma) · [hello.noma](../examples/hello.noma) · [Lisensi · MITNC-1.1](../LICENSE)
