**[TR](#tr) | [ENG](#eng)**

> ⚠️ **Güvenlik Uyarısı:** Bu proje yalnızca eğitim amaçlıdır; tıbbi cihaz değildir ve teşhis için kullanılamaz. Devrede elektriksel izolasyon ve elektrot koruma dirençleri yoktur. Elektrotlar vücuda bağlıyken bilgisayar şarja veya prize (şebeke elektriğine) bağlı **olmamalı**, bilgisayara prize takılı hiçbir cihaz (monitör, yazıcı, harici disk, Ethernet kablosuyla modem vb.) **bağlanmamalıdır**; yalnızca pille çalışan bir dizüstü bilgisayar kullanın. Devreyi şebekeden beslemeyin. Kalp pili veya başka bir implantı olanlar ve kalp rahatsızlığı bulunanlar denememelidir.

<a id="tr"></a>

# Arduino Nano ile EKG Devresi ve Dijital Filtreler

💻 [Arduino kodu](ekg_signal_detect_code/ekg_signal_detect_code.ino)

Bu çalışmada, düşük genlikli EKG sinyalinin algılanması, koşullandırılması ve sayısal ortama aktarılması için bir ölçüm sistemi gerçekleştirilmiştir. Sinyal, vücuda yerleştirilen üç elektrot aracılığıyla alınmış; TL084 işlemsel yükselteçleriyle kurulan enstrümantasyon yükseltecinde güçlendirilmiştir. Yükseltilen sinyal, şebeke parazitini bastırmak amacıyla 50 Hz (Hertz) çentik filtreden ve yüksek frekanslı gürültüyü azaltmak amacıyla alçak geçiren filtreden geçirilmiştir. TL072 ile kurulan katta sinyal yeniden yükseltilmiş ve negatif değerlerin okunabilmesi için 2,5 V seviyesine ötelenmiştir. Analog devreler ±9 V pil kaynağından beslenmiş, koşullandırılan sinyal Arduino Nano'nun A7 girişine uygulanarak sayısallaştırılmıştır. Elde edilen verilere medyan, hareketli ortalama ve üstel hareketli ortalama filtreleri uygulanmıştır. Sistemin devre şeması Şekil 1'de verilmiştir.

<img src="circuit_schema/circuit_schema.svg" alt="Devre şeması">

**Şekil 1. Devre şeması**

### Mikrodenetleyici

Devrede Arduino Nano üzerinde bulunan ATmega328PB mikrodenetleyicisi kullanılmaktadır. Bu mikrodenetleyicinin özellikleri;

- 8-bit AVR mimari, harici kristal/rezonatör ile 16 MHz’e kadar çalışma.

- 32 KB Flash, 2 KB SRAM, 1 KB EEPROM.

- 10-bit ADC, donanımsal PWM kanalları, UART, SPI ve I2C (TWI) arayüzleri.

- Çalışma gerilimi 5V şeklindedir.

### Devre Tasarımı

Devre; enstrümantasyon yükselteci, çentik filtresi, alçak geçiren filtre, kazanç katı ve gerilim öteleme katından oluşmaktadır.

#### Enstrümantasyon Yükselteci

Elektrotlardan alınan diferansiyel sinyal, TL084'ün üç işlemsel yükselteciyle kurulan enstrümantasyon yükseltecine uygulanmıştır. Bu yapı, iki girişte ortak olan gürültüyü bastırırken iki elektrot arasındaki gerilim farkını yükseltmektedir. Katın kazancı aşağıdaki gibidir.

$$
K_1 = 1 + \frac{2R_1}{R_3} = 1 + \frac{2 \times 10\,k\Omega}{470\,\Omega} \approx 43{,}6
$$

#### Çentik (Notch) Filtresi

Şebeke parazitini bastırmak için çift-T yapısında bir çentik filtre kullanılmıştır. TL084'ün dördüncü işlemsel yükselteci tampon olarak bağlanmıştır. R = 32 kΩ ve C = 0,1 µF için merkez frekansı aşağıdaki gibidir.

$$
f_0 = \frac{1}{2\pi RC} \approx 49{,}7\,\text{Hz}
$$

#### Alçak Geçiren Filtre

Yüksek frekanslı gürültüyü azaltmak için R14 (10 kΩ) ve C5 (0,1 µF) ile birinci dereceden bir RC filtre oluşturulmuştur. Kesim frekansı aşağıdaki gibidir.

$$
f_c = \frac{1}{2\pi R_{14} C_5} \approx 159\,\text{Hz}
$$

#### Kazanç Katı

Sinyal, TL072 ile kurulan evirmeyen yükselteçte yeniden yükseltilmiştir. Buradaki kazanç aşağıdaki gibidir.

$$
K_2 = 1 + \frac{R_{16}}{R_{17}} = 1 + \frac{22\,k\Omega}{5{,}1\,k\Omega} \approx 5{,}3
$$

#### Gerilim Öteleme (DC offset) ve Tampon Katı

Arduino Nano negatif gerilimleri okuyamadığı için, R15 ve R18 (10 kΩ) ile sinyal yarıya indirilip 2,5 V seviyesine ötelenmiştir.

$$
V_{\text{çıkış}} = \frac{V_1 + 5\,\text{V}}{2}
$$

Burada $V_1$, kazanç katının çıkış gerilimidir. TL072'nin ikinci yükselteci tampon olarak kullanılmış ve çıkış A7 girişine verilmiştir. Toplam kazanç yaklaşık olarak 116'dır. ±10 mV giriş için A7 gerilimi yaklaşık 1,34–3,66 V aralığında kalmaktadır.

$$
K_T = K_1 \times K_2 \times 0{,}5 \approx 116
$$

#### Elektrotlar ve Bağlantı Kablosu

EKG sinyalinin vücut yüzeyinden algılanmasında tek kullanımlık, jelli Ag/AgCl (gümüş/gümüş klorür) yüzey elektrotları kullanılmıştır. Bu elektrotlar, kalbin vücutta oluşturduğu iyonik akımı elektronik devrenin işleyebileceği elektriksel sinyale dönüştürmektedir.

Ölçümde üç elektrot kullanılmıştır. İki algılama elektrodu sağ ve sol köprücük kemiklerinin altına, referans elektrodu ise sağ alt karın bölgesine yerleştirilmiştir. Elektrotlar devreye ekranlı kablo ile bağlanmış, elektromanyetik paraziti azaltmak için kablonun ekranı devrenin toprak hattına (GND) bağlanmıştır. Kablonun içindeki hatlar jumper kablolar ile lehimlenip devreye bağlanmıştır. Şekil 2'de kullanılan ölçüm kablosu, Şekil 3'te ise devrenin yukarıdan görünümü gösterilmiştir.

<img src="images/cable.jpeg" alt="Ölçüm kablosu" width="400">

**Şekil 2. Ölçüm kablosu**

<img src="images/circuit.jpeg" alt="Devrenin yukarıdan görünümü" width="400">

**Şekil 3. Devrenin yukarıdan görünümü (Güç ve elektrot bağlantıları olmadan)**

### Kodlama ve Veri Okuma

Kodlar, Arduino IDE ortamında yazılmıştır. A7 girişinden 2 ms (milisaniye) aralıklarla alınan 10 ADC okumasının ortalaması bir örnek olarak kaydedilmiş, böylece yaklaşık 40-47 Hz hızında veri elde edilmiştir. Bu işlem aynı zamanda 50 Hz şebeke parazitini azaltmaktadır. Her örneğe medyan (N=3), hareketli ortalama (N=3) ve üstel hareketli ortalama-EMA (α=0,5) filtreleri ayrı ayrı uygulanmıştır. Ham ve filtrelenmiş veriler 115200 baud hızında seri port üzerinden bilgisayara aktarılmış ve Seri Çizici ile izlenmiştir.

```cpp
float med = ortanca(x, x1, x2);      // medyan
float ort = (x + x1 + x2) / 3.0;     // hareketli ortalama
ema = 0.5 * x + 0.5 * ema;           // EMA
```

- **Medyan Filtre:** Önce yeni örnek okunur ve önceki iki örnekle birlikte ele alınır. Bu üç değer küçükten büyüğe sıralanır ve ortadaki değer çıkış olarak verilir. Ardından saklanan önceki örnekler güncellenir ve işlem yeni örnek için tekrarlanır.

```
y[n] = medyan{x[n], x[n−1], x[n−2]}
```

- **Hareketli Ortalama Filtresi:** Yeni örnek okunduktan sonra önceki iki örnekle toplanır ve toplam üçe bölünür. Elde edilen değer çıkış olarak verilir. Ardından en eski örnek atılır, yeni örnek belleğe alınır ve işlem tekrarlanır.

```
y[n] = (x[n] + x[n−1] + x[n−2]) / 3
```

- **Üstel Hareketli Ortalama (EMA) Filtresi:** Başlangıçta filtre çıkışına ilk örneğin değeri atanır. Her yeni örnekte, okunan değer ile bir önceki çıkışın yarıları toplanarak yeni çıkış hesaplanır. Bu değer hem çıkış olarak verilir hem de sonraki adımda kullanılmak üzere saklanır.

```
y[n] = α·x[n] + (1−α)·y[n−1], α = 0,5
```

Tasarlanan devre ile elde edilen ham sinyal Şekil 4'te verilmiştir. Düzenli aralıklarla tekrarlayan R tepeleri ve T dalgaları gözlenmiş, kalp hızı yaklaşık 73 atım/dakika olarak hesaplanmıştır. P ve Q dalgaları ise net olarak ayırt edilememiştir. Bunun düşük sinyal genliği ve düşük örnekleme hızından kaynaklandığı değerlendirilmektedir.

<img src="images/raw_signal.png" alt="Ham EKG sinyali">

**Şekil 4. Arduino Nano ile kaydedilen ham EKG sinyali (Grafik, ham veri kullanılarak Python programlama dili ile çizilmiştir).**

## KAYNAKÇA

 BrunoV18, "DIY ECG + Arduino + LabView," Instructables, 17 Temmuz 2016. \[Çevrim içi\]. Erişim: <https://www.instructables.com/DIY-ECG-Arduino-LabView/> (Erişim tarihi: 24.12.2026).

## EK-1. Arduino Kodu

Kodun tamamı: [ekg_signal_detect_code/ekg_signal_detect_code.ino](ekg_signal_detect_code/ekg_signal_detect_code.ino)

---

<a id="eng"></a>

# ECG Circuit and Digital Filters with Arduino Nano

> ⚠️ **Safety Warning:** This project is for educational purposes only; it is not a medical device and must not be used for diagnosis. The circuit has no electrical isolation or electrode protection resistors. While electrodes are attached to the body, the computer must **not** be connected to a charger, a wall outlet or any other source of mains power, and **no** mains-powered device (monitor, printer, external drive, modem via Ethernet cable, etc.) may be connected to it; use only a laptop running on battery. Never power the circuit from the mains. Do not try this if you have a pacemaker, another implant or a heart condition.

💻 [Arduino code](ekg_signal_detect_code/ekg_signal_detect_code.ino)

In this study, a measurement system was built to detect a low-amplitude ECG signal, condition it and transfer it to the digital domain. The signal was picked up by three electrodes placed on the body and amplified by an instrumentation amplifier built with TL084 operational amplifiers. The amplified signal was passed through a 50 Hz (Hertz) notch filter to suppress power line interference and through a low-pass filter to reduce high-frequency noise. It was then amplified again in a TL072 stage and shifted to a 2.5 V level so that negative values could be read. The analog circuits were powered by a ±9 V battery supply, and the conditioned signal was applied to the A7 input of the Arduino Nano and digitized. Median, moving average and exponential moving average filters were applied to the acquired data. The circuit schematic is given in Figure 1.

<img src="circuit_schema/circuit_schema.svg" alt="Circuit schematic">

**Figure 1. Circuit schematic**

### Microcontroller

The circuit uses the ATmega328PB microcontroller on the Arduino Nano. Its features are:

- 8-bit AVR architecture, up to 16 MHz with an external crystal/resonator.

- 32 KB Flash, 2 KB SRAM, 1 KB EEPROM.

- 10-bit ADC, hardware PWM channels, UART, SPI and I2C (TWI) interfaces.

- 5 V operating voltage.

### Circuit Design

The circuit consists of an instrumentation amplifier, a notch filter, a low-pass filter, a gain stage and a voltage level-shifting stage.

#### Instrumentation Amplifier

The differential signal from the electrodes is applied to an instrumentation amplifier built with three of the TL084 operational amplifiers. This structure suppresses the noise common to both inputs while amplifying the voltage difference between the two electrodes. The gain of the stage is as follows.

$$
K_1 = 1 + \frac{2R_1}{R_3} = 1 + \frac{2 \times 10\,k\Omega}{470\,\Omega} \approx 43.6
$$

#### Notch Filter

A twin-T notch filter is used to suppress power line interference. The fourth operational amplifier of the TL084 is connected as a buffer. For R = 32 kΩ and C = 0.1 µF, the center frequency is as follows.

$$
f_0 = \frac{1}{2\pi RC} \approx 49.7\,\text{Hz}
$$

#### Low-Pass Filter

A first-order RC filter is formed with R14 (10 kΩ) and C5 (0.1 µF) to reduce high-frequency noise. The cutoff frequency is as follows.

$$
f_c = \frac{1}{2\pi R_{14} C_5} \approx 159\,\text{Hz}
$$

#### Gain Stage

The signal is amplified again in a non-inverting amplifier built with the TL072. The gain here is as follows.

$$
K_2 = 1 + \frac{R_{16}}{R_{17}} = 1 + \frac{22\,k\Omega}{5.1\,k\Omega} \approx 5.3
$$

#### Voltage Level Shifting (DC Offset) and Buffer Stage

Since the Arduino Nano cannot read negative voltages, the signal is halved and shifted to a 2.5 V level using R15 and R18 (10 kΩ).

$$
V_{\text{out}} = \frac{V_1 + 5\,\text{V}}{2}
$$

Here, $V_1$ is the output voltage of the gain stage. The second amplifier of the TL072 is used as a buffer, and its output is connected to the A7 input. The total gain is approximately 116. For a ±10 mV input, the A7 voltage stays in the range of about 1.34–3.66 V.

$$
K_T = K_1 \times K_2 \times 0.5 \approx 116
$$

#### Electrodes and Connection Cable

Disposable Ag/AgCl (silver/silver chloride) gel surface electrodes were used to pick up the ECG signal from the body surface. These electrodes convert the ionic current generated by the heart into an electrical signal that the electronic circuit can process.

Three electrodes were used in the measurement. The two sensing electrodes were placed below the right and left collarbones, and the reference electrode on the lower right abdomen. The electrodes were connected to the circuit with a shielded cable, and the cable shield was connected to the circuit ground (GND) to reduce electromagnetic interference. The wires inside the cable were soldered to jumper wires and connected to the circuit. Figure 2 shows the measurement cable used, and Figure 3 shows the top view of the circuit.

<img src="images/cable.jpeg" alt="Measurement cable" width="400">

**Figure 2. Measurement cable**

<img src="images/circuit.jpeg" alt="Top view of the circuit" width="400">

**Figure 3. Top view of the circuit (without power and electrode connections)**

### Coding and Data Acquisition

The code was written in the Arduino IDE. The average of 10 ADC readings taken from the A7 input at 2 ms (millisecond) intervals was recorded as one sample, giving a data rate of about 40-47 Hz. This process also reduces 50 Hz power line interference. Median (N=3), moving average (N=3) and exponential moving average (EMA, α=0.5) filters were applied separately to each sample. The raw and filtered data were sent to the computer over the serial port at 115200 baud and monitored with the Serial Plotter.

```cpp
float med = ortanca(x, x1, x2);      // median
float ort = (x + x1 + x2) / 3.0;     // moving average
ema = 0.5 * x + 0.5 * ema;           // EMA
```

- **Median Filter:** A new sample is read and taken together with the previous two samples. These three values are sorted in ascending order, and the middle one is given as the output. The stored previous samples are then updated, and the process is repeated for the next sample.

```
y[n] = median{x[n], x[n−1], x[n−2]}
```

- **Moving Average Filter:** After a new sample is read, it is added to the previous two samples and the sum is divided by three. The result is given as the output. The oldest sample is then discarded, the new one is stored, and the process is repeated.

```
y[n] = (x[n] + x[n−1] + x[n−2]) / 3
```

- **Exponential Moving Average (EMA) Filter:** At the start, the filter output is set to the value of the first sample. For each new sample, the new output is calculated by adding half of the value read and half of the previous output. This value is given as the output and also stored for the next step.

```
y[n] = α·x[n] + (1−α)·y[n−1], α = 0.5
```

The raw signal obtained with the designed circuit is given in Figure 4. Regularly repeating R peaks and T waves were observed, and the heart rate was calculated as about 73 beats per minute. The P and Q waves could not be clearly distinguished. This is considered to be due to the low signal amplitude and the low sampling rate.

<img src="images/raw_signal.png" alt="Raw ECG signal">

**Figure 4. Raw ECG signal recorded with the Arduino Nano (the graph was plotted in Python using the raw data).**

## REFERENCES

BrunoV18, "DIY ECG + Arduino + LabView," Instructables, July 17, 2016. \[Online\]. Available: <https://www.instructables.com/DIY-ECG-Arduino-LabView/> (Accessed: December 24, 2026).

## APPENDIX 1. Arduino Code

Full code: [ekg_signal_detect_code/ekg_signal_detect_code.ino](ekg_signal_detect_code/ekg_signal_detect_code.ino)
