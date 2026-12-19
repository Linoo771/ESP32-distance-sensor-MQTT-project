# Sistem Pemantauan Jarak Berbasis ESP32 dan Sensor Ultrasonik HC-SR04

Project IoT untuk mengukur jarak objek menggunakan ESP32 dan sensor ultrasonik HC-SR04, disimulasikan dengan Wokwi. Data dikirim melalui protokol MQTT ke Node-RED.

## Cara Kerja

1. ESP32 memberi pulsa HIGH 10 mikrodetik pada pin TRIG HC-SR04.
2. Durasi pulsa ECHO dibaca dan diubah menjadi jarak dalam centimeter.
3. Status ditentukan dari jarak: di bawah 20 cm **Dekat**, 20-100 cm **Sedang**, di atas 100 cm **Jauh**.
4. Data dikirim setiap 2 detik dalam format JSON ke topik MQTT `praktikum/iot-jarak` melalui broker publik `broker.hivemq.com`.
5. Node-RED menerima dan menampilkan data pada panel debug.

Contoh data yang dikirim:

```json
{"jarak_cm":66.9,"status":"Sedang"}
```

## Koneksi Pin

| Pin Sensor | Pin ESP32 | Keterangan |
|---|---|---|
| VCC | 5V | Suplai daya sensor |
| GND | GND | Ground |
| TRIG | GPIO 5 | Pemicu gelombang ultrasonik |
| ECHO | GPIO 18 | Penerima pantulan gelombang |

## Cara Menjalankan Simulasi

1. Buka [wokwi.com](https://wokwi.com), buat project ESP32 baru.
2. Salin isi `diagram-wokwi-sensor-jarak.json` ke tab `diagram.json`, pastikan terlihat 4 kabel.
3. Salin isi `esp32_sensor_jarak_mqtt.ino` ke tab `sketch.ino`.
4. Tambahkan library **PubSubClient** melalui Library Manager.
5. Klik tombol play, klik komponen HC-SR04, lalu geser slider jaraknya.
6. Impor `node-red-flow-iot.json` ke Node-RED, klik Deploy, dan lihat data masuk pada panel debug.

## Hasil Pengujian

| Posisi Pengujian | Jarak Terbaca (cm) | Status |
|---|---|---|
| Dekat | 10,0 | Dekat |
| Sedang | 66,9 | Sedang |
| Jauh | 141 | Jauh |

## Teknologi

ESP32, sensor ultrasonik HC-SR04, Wokwi, MQTT (PubSubClient), Node-RED.
