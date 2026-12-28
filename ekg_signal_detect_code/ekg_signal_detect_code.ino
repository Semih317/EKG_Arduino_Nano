const int ADC_PIN = A7;

float x1 = 0, x2 = 0, ema = 0;
bool ilk = true;

float ortanca(float a, float b, float c) {
  return max(min(a, b), min(max(a, b), c));
}

void setup() {
  Serial.begin(115200);
}

void loop() {
  int toplam = 0;
  for (int i = 0; i < 10; i++) {
    toplam += analogRead(ADC_PIN);
    delay(2);
  }
  float x = toplam / 10.0;
  if (ilk) { x1 = x2 = ema = x; ilk = false; }

  float med = ortanca(x, x1, x2);
  float ort = (x + x1 + x2) / 3.0;
  ema = 0.5 * x + 0.5 * ema;
  x2 = x1;
  x1 = x;

  Serial.print("Ham:");       Serial.print(x);
  Serial.print(",Medyan:");   Serial.print(med - 20);
  Serial.print(",Ortalama:"); Serial.print(ort - 40);
  Serial.print(",EMA:");      Serial.println(ema - 60);
}
