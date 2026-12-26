# Dil Kursu Otomasyonu

Isparta Uygulamalı Bilimler Üniversitesi - Teknoloji Fakültesi Bilgisayar Mühendisliği Bölümü **BLG-101 Algoritma ve Programlamaya Giriş** dersi kapsamında C++ ile geliştirilmiş konsol tabanlı **Dil Kursu Otomasyonu** projesidir.

## Özellikler

Veriler ikili (binary) dosya (`dilkursu.dat`) üzerinde kalıcı olarak saklanmaktadır.

- **Öğrenci Kayıt Ekleme:** Öğrenci numarası (tekrar kontrolü ile), ad, soyad, telefon, kurs dili, seviye (A1-C2), eğitim süresi (hafta) ve kurs ücreti bilgilerini kaydeder.
- **Öğrenci Listeleme:** Kayıtlı tüm öğrencileri tablo halinde listeler, toplam kayıt sayısını ve toplam kurs gelirini hesaplar.
- **Öğrenci Arama:** Öğrenci numarasına veya adına (büyük/küçük harf duyarsız) göre arama yapar.
- **Öğrenci Kayıt Silme:** Seçilen öğrenci numarasına sahip kaydı onay alarak `yedek.dat` üzerinden güvenli biçimde siler.
- **Öğrenci Kayıt Düzenleme:** Mevcut kaydı ekranda gösterir ve girilen yeni bilgilerle günceller.
- **Dile Göre Listeleme:** Belirtilen kurs diline kayıtlı öğrencileri filtreler ve o dile ait toplam öğrenci sayısı ile geliri gösterir.

## Kullanılan Teknolojiler ve Yapılar

- **Dil:** C++
- **Kütüphaneler:** `iostream`, `fstream`, `iomanip`, `cstring`, `cctype`, `conio.h`, `locale.h`
- **Yapılar:** `struct Ogrenci`, ikili dosya işlemleri (`ios::binary`), fonksiyonlar, döngüler ve `switch-case` kontrol yapısı

## Derleme ve Çalıştırma

Dev-C++ veya MinGW (`g++`) kullanarak derleyebilirsiniz:

```bash
g++ dil_kursu_otomasyonu.cpp -o dil_kursu_otomasyonu.exe
dil_kursu_otomasyonu.exe
```

## Proje Dosyaları

- `dil_kursu_otomasyonu.cpp` — Projenin kaynak kodu
- `README.md` — Proje açıklaması ve kullanım bilgileri
- `.gitignore` — Derleme çıktıları ve geçici veri dosyalarını hariç tutar
