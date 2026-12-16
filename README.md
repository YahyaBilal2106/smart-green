# smart-green

Arduino UNO (ATmega328P) tabanlı akıllı sera sıcaklık ve aydınlatma kontrol istasyonu. Sistem, ortam ışık şiddetini ve sıcaklık değişimlerini analog sensörler aracılığıyla sürekli olarak izler, potansiyometre üzerinden dinamik olarak ayarlanan eşik değerlerine göre LED ve buzzer çıkışlarını yönetir.

## Proje Mimarisi

Devre, dört ayrı analog giriş hattı ve bunlara bağlı dijital çıkış eyleyicileri üzerine kuruludur. Tüm sensörlerin karar eşikleri, kod değişikliğine gerek kalmadan donanım üzerindeki potansiyometre aracılığıyla oransal olarak ölçeklendirilebilir.

| Pin | Bileşen | Yön | Görev |
| :--- | :--- | :--- | :--- |
| A0 | RV1 (10 kΩ Potansiyometre) | Giriş | 0.50 - 1.50 arası dinamik eşik katsayısı üretimi |
| A1 | LDR1 + R1 (10 kΩ) | Giriş | Ortam ışık şiddeti ölçümü |
| A2 | RT1 (NTC) + R2 (10 kΩ) | Giriş | Negatif sıcaklık katsayılı termal ölçüm |
| A3 | RT2 (PTC) + R3 (10 kΩ) | Giriş | Pozitif sıcaklık katsayılı ikincil termal ölçüm |
| D2 | Sarı LED (D3) + 220 Ω | Çıkış | Düşük ışık durumunda aydınlatma / görsel uyarı |
| D3 | Kırmızı LED (D2) + 220 Ω | Çıkış | NTC sıcaklık eşiği görsel alarmı |
| D4 | Yeşil LED (D1) + 220 Ω | Çıkış | PTC termal durum göstergesi |
| D5 | Buzzer (BUZ1) | Çıkış | NTC eşiği için 1 kHz / 100 ms sesli alarm |

Not: Proteus simülasyon şemasında LED'ler doğrudan dijital pinlere bağlıdır; fiziksel breadboard kurulumunda her LED ile seri bağlı 220 Ω akım sınırlayıcı direnç kullanılmalıdır.

## Çalışma Mantığı

Sistem her 250 ms'de bir (4 Hz örnekleme frekansı) tüm analog kanalları 10-bit ADC çözünürlüğü (0-1023) ile okur ve aşağıdaki kurallara göre çıkışları günceller:

1. **Dinamik Eşik Kalibrasyonu (A0):**
   Potansiyometreden okunan ham değer aşağıdaki formülle bir hassasiyet çarpanına dönüştürülür:
   `esikKatsayisi = 0.5 + (potVal / 1023.0)`
   Bu çarpan, diğer üç sensörün referans sınırlarını eş zamanlı olarak daraltır veya genişletir.

2. **Aydınlatma Kontrolü (A1 -> D2):**
   Ortam karardığında LDR direnci yükselir ve A1 pinindeki gerilim düşer. Okunan `ldrVal` değeri `500 * esikKatsayisi` sınırının altına indiğinde D2 çıkışı `HIGH` durumuna geçerek sarı LED'i yakar.

3. **NTC Sıcaklık İzleme ve Alarm (A2 -> D3, D5):**
   NTC sensörü üzerinden okunan `ntcVal` değeri `700 * esikKatsayisi` eşiğinin altında kaldığında D3 pinindeki kırmızı LED yanar ve D5 pinindeki buzzer 1000 Hz frekansında 100 ms süreyle sesli uyarı üretir.

4. **PTC Termal Durum Kontrolü (A3 -> D4):**
   NTC'ye zıt direnç-sıcaklık karakteristiğine sahip PTC hattında, ortam sıcaklığı arttıkça sensör direnci büyür ve A3 gerilimi düşer. `ptcVal` değeri `1000 * esikKatsayisi` sınırının altına indiğinde D4 pinindeki yeşil LED aktif edilir.

## Seri Haberleşme Çıktısı

Mikrodenetleyici, donanımsal UART arayüzü üzerinden `9600 baud` hızında ham ADC verilerini sürekli olarak aktarır. Seri monitör çıktı formatı aşağıdaki gibidir:

```text
POT: 512 | LDR: 420 | NTC: 685 | PTC: 910
```

## Depo Yapısı

```text
smart-green/
├── firmware/
│   └── smart_greenhouse.ino      # Arduino UNO kontrol yazılımı
├── hardware/                     # Proteus simülasyon ve devre tasarım dosyaları
├── media/                        # Devre şeması ve proje görselleri
├── Teknik Çalışma ve Hat Analizi.pdf
└── README.md
```

Devrenin hat bazlı detaylı elektronik analizi ve blok diyagramları için depo kök dizinindeki [Teknik Çalışma ve Hat Analizi.pdf](./Teknik%20%C3%87al%C4%B1%C5%9Fma%20ve%20Hat%20Analizi.pdf) dokümanı incelenebilir.

## Kurulum ve Çalıştırma

1. Depoyu yerel makinenize klonlayın:
   ```bash
   git clone https://github.com/YahyaBilal2106/smart-green.git
   ```
2. `hardware/` dizinindeki Proteus dosyasını açarak simülasyonu inceleyin veya şemaya uygun fiziksel devreyi kurun.
3. `firmware/smart_greenhouse.ino` dosyasını Arduino IDE ile açın.
4. Kart olarak **Arduino UNO** ve bağlı seri portu seçerek yazılımı yükleyin.
5. Anlık sensör değerlerini takip etmek için Seri Monitörü **9600 baud** hızında başlatın.

## Geliştiriciler

- Ali Uçar - [@AUCorporation](https://github.com/AUCorporation)
- Yahya Bilal Bolat - [@YahyaBilal2106](https://github.com/YahyaBilal2106)
- Fatih Murathan Uçar - [@FatihMurathan1453](https://github.com/FatihMurathan1453)
