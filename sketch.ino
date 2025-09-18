#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h> // Include DHT library

// Atur lebar dan tinggi layar OLED
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// Definisikan pin dan tipe sensor DHT
#define DHTPIN 4 // Pin digital yang terhubung ke pin data DHT
#define DHTTYPE DHT22 // Sensor ini lebih akurat // Ganti dengan DHT22 jika Anda menggunakannya

DHT dht(DHTPIN, DHTTYPE); // Inisialisasi objek DHT

// LED pin
#define LED_PIN 2   // ganti sesuai pin LED kamu

void setup() {
  Serial.begin(115200);

  Wire.begin(21, 19);  // SDA=21, SCL=19


  // Inisialisasi layar dengan alamat I2C 0x3C
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("Alokasi SSD1306 Gagal"));
    for(;;);
  }

  // Inisialisasi sensor DHT
  dht.begin();

  // Atur pin LED
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW); // LED awal mati
  
  // Tampilkan pesan awal di layar
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0,0);
  display.println(F("Sensor DHT"));
  display.display();
  delay(3000); 
}

void loop() {
  // Tunggu beberapa detik antara pembacaan
  delay(2000);

  // Baca suhu dari sensor
  float temperatureC = dht.readTemperature();
  float humidity = dht.readHumidity();

  // Periksa apakah pembacaan gagal
  if (isnan(temperatureC) || isnan(humidity)) {
    Serial.println(F("Gagal membaca dari sensor DHT!"));
    display.clearDisplay();
    display.setCursor(0,0);
    display.print(F("Gagal membaca"));
    display.display();
    return;
  }

  // Kontrol LED jika suhu minus
  if (temperatureC < -40) {
    digitalWrite(LED_PIN, HIGH); // LED nyala
  } else {
    digitalWrite(LED_PIN, LOW);  // LED mati
  }

  // Bersihkan layar untuk menampilkan nilai baru
  display.clearDisplay();
  
  // Tampilkan Suhu
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0,0);
  display.print(F("Suhu: "));
  display.setTextSize(2);
  display.print(temperatureC);
  display.print((char)247);
  display.print("C");
  
  // Tampilkan Kelembaban
  display.setTextSize(1);
  display.setCursor(0, 30);
  display.print(F("Kelembaban: "));
  display.setTextSize(2);
  display.print(humidity);
  display.print("%");
  
  // Perbarui tampilan layar
  display.display();
}
