#include "config.h"
#include <WiFi.h> // Pastikan library WiFi ESP32 terinstall
#include "AdafruitIO_WiFi.h"

AdafruitIO_WiFi io(IO_USERNAME, IO_KEY, WIFI_SSID, WIFI_PASS);

// Feed MQ-2
AdafruitIO_Feed *gas = io.feed("gas_mq2");

// Pin ADC untuk MQ2 (Pin 34 adalah ADC1, aman digunakan dengan WiFi)
int mq2Pin = 34; 

void setup() {
  // 1. Pastikan Baud Rate di Serial Monitor = 115200
  Serial.begin(115200);
  
  // Tunggu sebentar agar serial siap
  delay(1000); 

  Serial.println("\nMemulai Koneksi...");
  Serial.print("Menghubungkan ke Adafruit IO");

  io.connect();

  // Tunggu sampai status CONNECTED
  while(io.status() < AIO_CONNECTED) {
    Serial.print(".");
    delay(500);
  }

  Serial.println();
  Serial.println(io.statusText()); // Cetak status koneksi
  Serial.println("Connected!");
  
  // Kirim nilai awal 0 untuk tes koneksi
  gas->save(0);
}

void loop() {
  // 2. WAJIB ADA: Mempertahankan koneksi dan mengirim paket data
  io.run();

  int sensorValue = analogRead(mq2Pin);
  
  Serial.print("MQ2 Value: ");
  Serial.println(sensorValue);

  // Kirim data ke dashboard
  gas->save(sensorValue);

  // 3. PENTING: Jangan terlalu cepat.
  // Akun Free Adafruit IO dibatasi max 30-60 data per menit.
  // Delay 5000ms (5 detik) jauh lebih aman dan stabil daripada 2000ms.
  delay(5000); 
}