# Akıllı Çoklu Oda Isıtma ve Kombi Otomasyon Sistemi (Smart HVAC Controller)

## 📌 Proje Hakkında
Bu proje, 4 farklı bağımsız odanın sıcaklık verilerini toplayarak merkezi bir kombi sistemini tam otomatik olarak yöneten dağıtık bir gömülü sistem (distributed embedded system) tasarımıdır. Proje, donanım mimarisi ve yazılım algoritmalarının entegrasyonuyla enerji tasarrufu sağlamayı ve konforu artırmayı hedeflemektedir.

## 🎯 Projenin Amacı ve Çalışma Mantığı
Sistem temelde 1 adet Merkez Kontrol Ünitesi (Master) ve 4 adet Uç Birimden (Slave - Oda Modülleri) oluşmaktadır. 
* Her oda kendi anlık sıcaklığını ölçer ve kullanıcının belirlediği hedef (set) sıcaklığıyla karşılaştırır.
* Elde edilen veriler UART haberleşme protokolü üzerinden asenkron olarak ana merkeze iletilir.
* Ana modül, gelen paketleri filtreler, histerezis (±1°C) algoritmasını uygular ve hangi odanın valfinin açılacağına veya ana kombinin çalıştırılıp çalıştırılmayacağına karar verir.

## ✨ Temel Özellikler
* **Çoklu Düğüm Haberleşmesi (Multi-node Communication):** 4 farklı modülün tek bir UART hattı üzerinden AND kapısı topolojisiyle veri çakışması (collision) olmadan haberleşmesi.
* **Durum Takibi (State-Tracking) ile Arayüz Optimizasyonu:** GLCD ekranlarda titremeyi (flickering) önlemek amacıyla sadece verilerde değişim olduğunda ekranı güncelleyen render algoritması.
* **Histerezis Kontrolü:** Rölelerin ve valflerin yıpranmasını önlemek için sisteme entegre edilmiş dalgalanma payı.
* **Paket Doğrulama Filtresi:** İletişim hattındaki gürültüleri ve bozuk paketleri ayıklayan String güvenlik mekanizması.

## 🛠️ Kullanılan Donanım ve Bileşenler
* Mikrodenetleyici: 5x PIC16F877A
* Ekran: 5x 128x64 Grafik LCD (GLCD)
* Sıcaklık Sensörü: 4x LM35
* Kullanıcı Girişi: 4x Potansiyometre (Set değeri ayarı için ADC üzerinden)
* Güç Kontrolü: 5x 5V Röle, BC547 NPN Transistör ve 1N4007 Koruma Diyotları

## 💻 Kullanılan Yazılım ve Araçlar
* **Derleyici:** CCS C Compiler
* **Simülasyon:** Proteus Design Suite
* **Dil:** C Programlama Dili

## ⚙️ Sistem Mimarisi ve İletişim Protokolü
Sistem, `[ODA_ID],[ANLIK_ISI],[HEDEF_ISI]` formatında 8 karakterlik veri paketleri kullanır (Örn: `O1,22,25`). Veri hattındaki hat çekişmelerini (bus contention) önlemek amacıyla her bir oda modülü (O1, O2, O3, O4) verilerini sırasıyla 1000ms, 1300ms, 1600ms ve 1900ms gibi **asimetrik periyotlarla** gönderir.

## 🚧 Karşılaşılan Zorluklar ve Mühendislik Çözümleri
Bu projeyi geliştirirken donanım ve yazılımın kesiştiği noktalarda karşılaşılan problemler ve üretilen çözümler:
1. **Veri Çarpışması (Data Collision):** Odaların aynı anda veri göndermesi sonucu paketlerin bozulması, asimetrik gönderim süreleri ve ana modülde "strlen()" tabanlı paket uzunluk filtresi kurularak çözüldü.
2. **Open-Drain Pin Kısıtlaması:** PIC16F877A'nın RA4 pininin donanımsal yapısı gereği (Açık Kollektör) doğrudan 5V verememesi sorunu tespit edildi ve donanım tasarımı buna göre revize edilerek röle kontrolü RA5 pinine kaydırıldı.
3. **Floating Pin (Yüzen Pin) Gürültüleri:** Okuma hatlarında oluşan kararsızlıklar, ADC kanallarına geçiş (Potansiyometre kullanımı) ve yazılımsal kararlılık (settling) gecikmeleri ile giderildi.
4. **Bloklayıcı Gecikmeler (Blocking Delays):** `delay_ms` gibi işlemciyi donduran fonksiyonlar yerine dinamik sayaç yapıları kurularak sistemin kullanıcının tepkilerine (potansiyometre dönüşlerine) anında yanıt vermesi sağlandı.

## 🚀 Kurulum ve Simülasyonun Çalıştırılması
1. Depoyu bilgisayarınıza klonlayın: `git clone [https://github.com/enesbboz/Akilli-Kombi-Otomasyon-Sistemi]
2. Klasör içindeki `.pdsprj` uzantılı Proteus dosyasını açın.
3. `Hex Dosyaları` klasöründeki ilgili derlenmiş çıktıları, Proteus'taki PIC mikrodenetleyicilerine (Merkez ve Odalar) tanımlayın (Oda 4 için `oda4.hex` vb.).
4. Simülasyonu başlatın ve oda sıcaklıklarını/potansiyometre değerlerini değiştirerek sistemin tepkilerini gözlemleyin.

## 👨‍💻 Geliştirici
**Enes Boz** *Elektrik-Elektronik Mühendisliği Öğrencisi* LinkedIn: [www.linkedin.com/in/enesbboz]
