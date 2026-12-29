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
<a href="README.id.md">Bahasa Indonesia</a> |
<strong>Türkçe</strong>
</p>

<p align="center"><img src="badges.svg" alt="Noma 0.1 · AI only · MITNC-1.1"></p>

<p align="center"><a href="../AI.md">Yapay zekâ ajanları için kılavuz (English)</a></p>

<p align="center"><strong>Noma kodunu yalnızca yapay zekâ yazabilir. İnsanların elle kod yazması kesinlikle yasaktır.</strong></p>

<p align="center">İnsanlığa koca bir klavye verdik. Onlarca yıl Tab tuşuna mı yoksa boşluk tuşuna mı basacaklarını tartıştılar. Yazma yetkilerini geri aldık.</p>

## Başlarken

Noma, yapay zekâ çağı için bir programlama dilidir. İnsanlar ister, yapay zekâ kod yazar, derleyici de boşlukları yargılar. Tek bir Windows x64 dosyasıyla çevrimdışı program çalıştırabilir ve dört platform için derleme yapabilirsiniz.

Deponun kök dizininde PowerShell’i açıp örneği çalıştırın.

```powershell
.\noma.exe run examples/hello.noma
```

```text
你好，我不是人类
```

*Merhaba, ben insan değilim.*

Örnek program Turing testimizi geçti. İnsan olup olmadığını sorduk. Hayır dedi. İnandık.

> **Ya yapay zekâ hata yaparsa?**
>
> Gereksinimleri programın gerçek davranışıyla eşleşene kadar değiştirin.

## Söz dizimi ve satır denetimi

Noma işlevleri, özyinelemeyi, döngüleri, tam sayıları, bayt dizelerini ve listeleri destekler. Kodun görünür kısmı aşağıdadır.

```python
def sum_to(n):
    if n == 0:
        return 0
    return n + sum_to(n - 1)

print(sum_to(10))
```

Her girinti düzeyi için tam dört ASCII boşluğu, ikili işleçlerin iki yanında ve virgüllerden sonra birer boşluk kullanın. Sekmeler, satır sonu boşlukları ve CRLF hataya neden olur. Dosyayı UTF-8 olarak kaydedip LF ile bitirin.

Her satırın sonundaki sekiz görünmez Unicode karakteri bir sağlama toplamı tutar. Hesaba satırın baytları, 1’den başlayan satır numarası ve son satır olup olmadığı katılır. İki satırın yerini değiştirmek çalıştırmayı engeller.

İşaretleri de üretmesi için yapay zekâya [bu talimatları](../AI.md) verin. `show` görünür kodu gösterir, `check` dosyayı denetler. Yazarlık konusunda dürüstlüğünüze güveniyoruz.

```powershell
.\noma.exe show examples/hello.noma
.\noma.exe check examples/hello.noma
```

## Dört hedef için derleme

```powershell
.\noma.exe build examples/hello.noma x64 hello.exe
.\noma.exe build examples/hello.noma 386 hello32.exe
.\noma.exe build examples/hello.noma arm hello-arm
.\noma.exe build examples/hello.noma wasm hello.wasm
```

`x64` Windows x86-64 · `386` Windows x86 · `arm` Linux ARMv7 · `wasm` WASI Preview 1

Her dosyada bir bayt kodu yorumlayıcısı bulunur. Linux ARMv7 sürümü hard-float ABI kullanır. Dosyayı kopyaladıktan sonra `chmod +x hello-arm` komutunu çalıştırmanız gerekebilir. WebAssembly için WASI Preview 1 destekli bir ortam gerekir.

## Kalite güvencesi

Derleyici Noma, sanal makine C ile yazıldı. Yapay zekâya nedenini sorduk. Destek kaydı açtı.

```powershell
.\noma.exe run tests/core.noma
powershell.exe -NoProfile -File tests/test.ps1
```

> Yapay zekâ da hata yapar. En azından artık hataları tekrar üretebiliyoruz.

[No Manual Authoring](reference.md) · [compiler.noma](../src/compiler.noma) · [hello.noma](../examples/hello.noma) · [Lisans · MITNC-1.1](../LICENSE)
