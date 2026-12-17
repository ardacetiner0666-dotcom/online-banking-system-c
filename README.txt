==================================================
CENG110 - Simple Banking System Project
==================================================

Proje Tanımı:
Bu proje, C dili kullanılarak geliştirilmiş, konsol tabanlı modüler bir bankacılık sistemidir. Sistemde kullanıcıların hesap oluşturması, para yatırması, çekmesi, transfer yapması ve işlem geçmişlerini görüntülemesi sağlanmıştır. 

Mimaride "Account" ve "Bank" olmak üzere iki farklı ADT (Abstract Data Type) kullanılmış ve Encapsulation (Kapsülleme) kurallarına sadık kalınarak veri yapıları gizlenmiştir. 
- Hesaplar, Banka içerisinde dinamik bir "Bağlı Liste" (Linked List) olarak tutulmaktadır.
- Her kullanıcının işlem geçmişi, "Yığın" (Stack) veri yapısı LIFO mantığı ile saklanmaktadır.

==================================================
Yöntem 1: Standart Derleme ve Çalıştırma (Terminal/CMD)
==================================================
Sistem, modüler dosyalar halinde tasarlanmıştır. Bu nedenle tüm .c dosyaları aynı anda derlenmelidir.

1. Komut satırını (Terminal / CMD) açın.
2. Dosyaların bulunduğu klasöre gidin (cd komutu ile).
3. Aşağıdaki komutu çalıştırarak projeyi derleyin:
   gcc main.c account.c bank.c -o banka_sistemi

4. Derleme işleminden sonra programı başlatın:
   - Windows için: .\banka_sistemi.exe
   - Mac/Linux için: ./banka_sistemi

==================================================
Yöntem 2: Tarayıcı Üzerinden Çalıştırma (OnlineGDB)
==================================================
Herhangi bir C derleyicisi kurmadan projeyi doğrudan internet tarayıcısı üzerinden de test edebilirsiniz:

1. https://www.onlinegdb.com/online_c_compiler adresine gidin.
2. Sol üstteki "New File" butonunu kullanarak şu isimlerde dosyalar oluşturun:
   - main.c
   - account.h
   - account.c
   - bank.h
   - bank.c
3. Proje klasöründeki kodları bu sekmelere sırasıyla kopyalayıp yapıştırın.
4. Üstteki yeşil renkli "Run" (veya F9) butonuna basarak sistemi alttaki konsol ekranından kullanmaya başlayabilirsiniz.

Not: Sistem, kapanışta verileri "kullanicilar.txt" dosyasına kaydeder. Lütfen programdan çıkarken her zaman menüdeki "3. Sistemi Kapat ve Kaydet" seçeneğini kullanınız.