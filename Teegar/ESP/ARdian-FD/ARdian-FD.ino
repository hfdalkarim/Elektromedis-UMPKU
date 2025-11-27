#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <UniversalTelegramBot.h>
#include <ArduinoJson.h>
#include <HTTPClient.h>
#include <SPI.h>
#include <Wire.h>

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128 
#define SCREEN_HEIGHT 64 
#define OLED_RESET     4 
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

const char* scriptUrl = "https://script.google.com/macros/s/AKfycbwozhiqVrKpUQu07Fn3OOIVR4Vo2v5gLkY5VdZhluegLO0q-XtP1DAu9qalop3xnjY/exec";
const char* ssid = "your_wifi_name";
const char* password = "your_wifi_password";
#include "DHT.h"
#define DHT22_PIN 19
DHT dht22(DHT22_PIN, DHT22);
#define BOTtoken "your_bot_token"  // your Bot Token (Get from Botfather)
#define CHAT_ID "your_chat_id"
WiFiClientSecure client;
UniversalTelegramBot bot(BOTtoken, client);
int botRequestDelay = 1000;
unsigned long lastTimeBotRan;
const int ledPin = 18;
int jumlahAngka = 0;
bool ledState = false;
bool jalanbos = false;
const int hi = 27;
//const int pinDht = 18;
const int lo = 5;
int count = 0;
String merk;String type;String noSeri;String noOrder; String tempatAlat;String tglTerima;
// data penting
int suhu1;int kelem1;
int set1=60; String has11;String has12;String has13;String has14;String has15;String has16;
int set2=90; String has21;String has22;String has23;String has24;String has25;String has26;
int set3=120; String has31;String has32;String has33;String has34;String has35;String has36;
int set4=150; String has41;String has42;String has43;String has44;String has45;String has46;
int set5=180; String has51;String has52;String has53;String has54;String has55;String has56;
int set6=210;String has61;String has62;String has63;String has64;String has65;String has66;
int suhu2;int kelem2;
int pilihan;
//String text;
void parsingPesan(String pesan, String &a, String &b, String &c, String &d, String &e, String &f) {
  int indexStart = 0;
  int indexEnd = pesan.indexOf('\n');
  int count = 1;

  while (indexEnd != -1) {
    String bagian = pesan.substring(indexStart, indexEnd);
    assignVariable(count, bagian, a, b, c, d, e, f);
    indexStart = indexEnd + 1;
    indexEnd = pesan.indexOf('\n', indexStart);
    count++;
  }

  // Tangani bagian terakhir jika tidak ada newline di akhir pesan
  if (indexStart < pesan.length()) {
    String bagian = pesan.substring(indexStart);
    assignVariable(count, bagian, a, b, c, d, e, f);
  }
}

void assignVariable(int count, String bagian, String &a, String &b, String &c, String &d, String &e, String &f) {
  switch (count) {
    case 1:
      a = bagian.substring(3);
      break;
    case 2:
      b = bagian.substring(3);
      break;
    case 3:
      c = bagian.substring(3);
      break;
    case 4:
      d = bagian.substring(3);
      break;
    case 5:
      e = bagian.substring(3);
      break;
    case 6:
      f = bagian.substring(3);
      break;
  }
}
void kirim(String nilai, char kolom, int baris) {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(scriptUrl);
    http.addHeader("Content-Type", "application/json");

    // Mengonversi kolom dari huruf ke nomor (A=1, B=2, dll.)
    int kolomNomor = toupper(kolom) - 'A' + 1;

    // Menyusun data JSON
    String jsonPayload = "{\"nilai\":" + String(nilai) + ",\"kolom\":" + String(kolomNomor) + ",\"baris\":" + String(baris) + "}";

    // Log JSON payload untuk debugging
    //Serial.print("JSON Payload: ");
    //Serial.println(jsonPayload);

    // Mengirim permintaan POST
    int httpResponseCode = http.POST(jsonPayload);
    
    if (httpResponseCode > 0) {
      Serial.print("Kode respons: ");
      Serial.println(httpResponseCode);
      String response = http.getString();
      //Serial.println(response);
    } else {
      Serial.print("Kesalahan pengiriman: ");
      Serial.println(httpResponseCode);
    }
    
    http.end();
  } else {
    Serial.println("Tidak terhubung ke WiFi");
  }
}

void handleNewMessages(int numNewMessages) {
  //Serial.println("handleNewMessages");
  //Serial.println(String(numNewMessages));

  for (int i=0; i<numNewMessages; i++) {
    // Chat id of the requester
    String chat_id = String(bot.messages[i].chat_id);
    if (chat_id != CHAT_ID){
      bot.sendMessage(chat_id, "Unauthorized user", "");
      continue;
    }
    
    // Print the received message
    String text = bot.messages[i].text;
    //Serial.println(text);

    String from_name = bot.messages[i].from_name;
    if (text == "/start") {
      String welcome = "hallo, " + from_name + ".\n";
      welcome += "Silahkan ikuti Alur Kalibrasi dibawah ini.\n";
      welcome += "/cek_suhu .\n";
      bot.sendMessage(chat_id, welcome, "");
      count = 3;
    }
    if (text == "/cek_suhu"&& count ==3){
      suhu1=dht22.readTemperature();
      kelem1=dht22.readHumidity();
      String welcome = "Suhu sekarang adalah = ";
      welcome += String(suhu1);
      welcome += " dan kelembaban = ";
      welcome += String(kelem1);
      welcome += "\n";
      welcome += "Persiapan Pengukuran Pertama 60 BPM\n";
      welcome += "Taruh Elektroda Doppler Ke-Kalibrator\n";
      welcome += "/lanjut.\n";
      bot.sendMessage(chat_id, welcome, "");
      count = 4;
      String suhu11 = String(suhu1);
      String kelem11 = String(kelem1);
      kirim(suhu11, 'I', 3);
      kirim(kelem11, 'I', 4);
    }
    if (text == "/lanjut"&& count ==4){
      ledState = true;
      String welcome = "Pengukuran Pertama Dimulai..";
      welcome += "\n";
      welcome += "jika mau mengulang silahkan tekan /ulangi \n";
      welcome += "\n";
      welcome += "Masukan nilai hasil pengukuran dalam format berikut\n";
      bot.sendMessage(chat_id, welcome, "");
      String welcome1 = "1. \n";
      welcome1 += "2. \n";
      welcome1 += "3. \n";
      welcome1 += "4. \n";
      welcome1 += "5. \n";
      welcome1 += "6. \n";
      bot.sendMessage(chat_id, welcome1, "");
      pilihan = set1;
      count = 5;
    }
    if (text == "/ulangi"&& count ==5){
      count = 5;
      ledState = true;
      pilihan = set1;
    }
    if (count == 5) {
      int index = text.indexOf('\n');
      if (index > 0) {
        parsingPesan(text,has11,has12,has13,has14,has15,has16);
        String hasil = "Nilai pengukuran tersimpan:\n";
        hasil += "1. " + String(has11) + "\n";
        hasil += "2. " + String(has12) + "\n";
        hasil += "3. " + String(has13) + "\n";
        hasil += "4. " + String(has14) + "\n";
        hasil += "5. " + String(has15) + "\n";
        hasil += "6. " + String(has16) + "\n";
        Serial.println(hasil);
        kirim(has11, 'D', 20);
        kirim(has12, 'E', 20);
        kirim(has13, 'F', 20);
        kirim(has14, 'G', 20);
        kirim(has15, 'H', 20);
        kirim(has16, 'I', 20);

        // Konfirmasi penyimpanan
        String welcome = "Hasil Pengukuran 60 BPM Berhasil Disimpan";
        welcome += "\n";
        welcome += "\n";
        welcome += "Persiapan Pengukuran ke-2 90 BPM\n";
        welcome += "Taruh Elektroda Doppler Ke-Kalibrator\n";
        welcome += "/lanjut.\n";
        bot.sendMessage(chat_id, welcome, "");
        count = 6;  // Lanjutkan proses berikutnya
        ledState = false;
    }
  }
    if (text == "/lanjut"&& count ==6){
      ledState = true;
      String welcome = "Pengukuran ke-2 Dimulai..";
      welcome += "\n";
      welcome += "jika mau mengulang silahkan tekan /ulangi \n";
      welcome += "\n";
      bot.sendMessage(chat_id, welcome, "");
      pilihan = set2;
      count = 7;
    }
    if (text == "/ulangi"&& count ==7){
      count = 7;
      ledState = true;
      pilihan = set2;
    }
    if (count == 7) {
      int index = text.indexOf('\n');
      if (index > 0) {
        parsingPesan(text,has21,has22,has23,has24,has25,has26);
        String hasil = "Nilai pengukuran tersimpan:\n";
        hasil += "1. " + String(has21) + "\n";
        hasil += "2. " + String(has22) + "\n";
        hasil += "3. " + String(has23) + "\n";
        hasil += "4. " + String(has24) + "\n";
        hasil += "5. " + String(has25) + "\n";
        hasil += "6. " + String(has26) + "\n";
        Serial.println(hasil);
        kirim(has21, 'D', 21);
        kirim(has22, 'E', 21);
        kirim(has23, 'F', 21);
        kirim(has24, 'G', 21);
        kirim(has25, 'H', 21);
        kirim(has26, 'I', 21);
        // Konfirmasi penyimpanan
        String welcome = "Hasil Pengukuran 90 BPM Berhasil Disimpan";
        welcome += "\n";
        welcome += "\n";
        welcome += "Persiapan Pengukuran ke-3 120 BPM\n";
        welcome += "Taruh Elektroda Doppler Ke-Kalibrator\n";
        welcome += "/lanjut.\n";
        bot.sendMessage(chat_id, welcome, "");
        count = 8;  // Lanjutkan proses berikutnya
        ledState = false;
      }
    }
    if (text == "/lanjut"&& count ==8){
      ledState = true;
      String welcome = "Pengukuran ke-3 Dimulai..";
      welcome += "\n";
      welcome += "jika mau mengulang silahkan tekan /ulangi \n";
      welcome += "\n";
      bot.sendMessage(chat_id, welcome, "");
      pilihan = set3;
      count = 9;
    }
    if (text == "/ulangi"&& count ==9){
      count = 9;
      ledState = true;
      pilihan = set3;
    }
    if (count == 9) {
      int index = text.indexOf('\n');
      if (index > 0) {
        // Pisahkan tiap nilai berdasarkan baris
        parsingPesan(text,has31,has32,has33,has34,has35,has36);

        // Konversi nilai menjadi integer dan simpan ke variabel global
        String hasil = "Nilai pengukuran tersimpan:\n";
        hasil += "1. " + String(has31) + "\n";
        hasil += "2. " + String(has32) + "\n";
        hasil += "3. " + String(has33) + "\n";
        hasil += "4. " + String(has34) + "\n";
        hasil += "5. " + String(has35) + "\n";
        hasil += "6. " + String(has36) + "\n";
        Serial.println(hasil);
        kirim(has31, 'D', 22);
        kirim(has32, 'E', 22);
        kirim(has33, 'F', 22);
        kirim(has34, 'G', 22);
        kirim(has35, 'H', 22);
        kirim(has36, 'I', 22);
        // Konfirmasi penyimpanan
        String welcome = "Hasil Pengukuran 120 BPM Berhasil Disimpan";
        welcome += "\n";
        welcome += "\n";
        welcome += "Persiapan Pengukuran ke-4 150 BPM\n";
        welcome += "Taruh Elektroda Doppler Ke-Kalibrator\n";
        welcome += "/lanjut.\n";
        bot.sendMessage(chat_id, welcome, "");
        count = 10;  // Lanjutkan proses berikutnya
        ledState = false;
      }
    }
    if (text == "/lanjut"&& count ==10){
      ledState = true;
      String welcome = "Pengukuran ke-4 Dimulai..";
      welcome += "\n";
      welcome += "jika mau mengulang silahkan tekan /ulangi \n";
      welcome += "\n";
      bot.sendMessage(chat_id, welcome, "");
      pilihan = set4;
      count = 11;
    }
    if (text == "/ulangi"&& count ==11){
      count = 11;
      ledState = true;
      pilihan = set4;
    }
    if (count == 11) {
      int index = text.indexOf('\n');
      if (index > 0) {
        // Pisahkan tiap nilai berdasarkan baris
        parsingPesan(text,has41,has42,has43,has44,has45,has46);
        String hasil = "Nilai pengukuran tersimpan:\n";
        hasil += "1. " + String(has41) + "\n";
        hasil += "2. " + String(has42) + "\n";
        hasil += "3. " + String(has43) + "\n";
        hasil += "4. " + String(has44) + "\n";
        hasil += "5. " + String(has45) + "\n";
        hasil += "6. " + String(has46) + "\n";
        Serial.println(hasil);
        kirim(has41, 'D', 23);
        kirim(has42, 'E', 23);
        kirim(has43, 'F', 23);
        kirim(has44, 'G', 23);
        kirim(has45, 'H', 23);
        kirim(has46, 'I', 23);
        // Konfirmasi penyimpanan
        String welcome = "Hasil Pengukuran 150 BPM Berhasil Disimpan";
        welcome += "\n";
        welcome += "\n";
        welcome += "Persiapan Pengukuran ke-5 180 BPM\n";
        welcome += "Taruh Elektroda Doppler Ke-Kalibrator\n";
        welcome += "/lanjut.\n";
        bot.sendMessage(chat_id, welcome, "");
        count = 12;  // Lanjutkan proses berikutnya
        ledState = false;
      }
    }
    if (text == "/lanjut"&& count ==12){
      ledState = true;
      String welcome = "Pengukuran ke-5 Dimulai..";
      welcome += "\n";
      welcome += "jika mau mengulang silahkan tekan /ulangi \n";
      welcome += "\n";
      bot.sendMessage(chat_id, welcome, "");
      pilihan = set5;
      count = 13;
    }
    if (text == "/ulangi"&& count ==13){
      count = 13;
      ledState = true;
      pilihan = set5;
    }
    if (count == 13) {
      int index = text.indexOf('\n');
      if (index > 0) {
        // Pisahkan tiap nilai berdasarkan baris
        parsingPesan(text,has51,has52,has53,has54,has55,has56);
        String hasil = "Nilai pengukuran tersimpan:\n";
        hasil += "1. " + String(has51) + "\n";
        hasil += "2. " + String(has52) + "\n";
        hasil += "3. " + String(has53) + "\n";
        hasil += "4. " + String(has54) + "\n";
        hasil += "5. " + String(has55) + "\n";
        hasil += "6. " + String(has56) + "\n";
        Serial.println(hasil);
        kirim(has51, 'D', 24);
        kirim(has52, 'E', 24);
        kirim(has53, 'F', 24);
        kirim(has54, 'G', 24);
        kirim(has55, 'H', 24);
        kirim(has56, 'I', 24);
        // Konfirmasi penyimpanan
        String welcome = "Hasil Pengukuran 180 BPM Berhasil Disimpan";
        welcome += "\n";
        welcome += "\n";
        welcome += "Persiapan Pengukuran ke-6 210 BPM\n";
        welcome += "Taruh Elektroda Doppler Ke-Kalibrator\n";
        welcome += "/lanjut.\n";
        bot.sendMessage(chat_id, welcome, "");
        count = 14;  // Lanjutkan proses berikutnya
        ledState = false;
      }
    }
    if (text == "/lanjut"&& count ==14){
      ledState = true;
      String welcome = "Pengukuran ke-6 Dimulai..";
      welcome += "\n";
      welcome += "jika mau mengulang silahkan tekan /ulangi \n";
      welcome += "\n";
      bot.sendMessage(chat_id, welcome, "");
      pilihan = set6;
      count = 15;
    }
    if (text == "/ulangi"&& count ==15){
      count = 15;
      ledState = true;
      pilihan = set6;
    }
    if (count == 15) {
      int index = text.indexOf('\n');
      if (index > 0) {
        // Pisahkan tiap nilai berdasarkan baris
        parsingPesan(text,has61,has62,has63,has64,has65,has66);
        String hasil = "Nilai pengukuran tersimpan:\n";
        hasil += "1. " + String(has61) + "\n";
        hasil += "2. " + String(has62) + "\n";
        hasil += "3. " + String(has63) + "\n";
        hasil += "4. " + String(has64) + "\n";
        hasil += "5. " + String(has65) + "\n";
        hasil += "6. " + String(has66) + "\n";
        Serial.println(hasil);
        kirim(has61, 'D', 25);
        kirim(has62, 'E', 25);
        kirim(has63, 'F', 25);
        kirim(has64, 'G', 25);
        kirim(has65, 'H', 25);
        kirim(has66, 'I', 25);
        // Konfirmasi penyimpanan
        String welcome = "Hasil Pengukuran 210 BPM Berhasil Disimpan";
        welcome += "\n";
        welcome += "Klik lanjut untuk pengukuran suhu dan kelembaban Akhir\n";
        welcome += "/lanjut.\n";
        bot.sendMessage(chat_id, welcome, "");
        count = 16;  // Lanjutkan proses berikutnya
        ledState = false;
      }
    }
    if (text == "/lanjut" &&count == 16) {
      suhu2=dht22.readTemperature();
      kelem2=dht22.readHumidity();
      String welcome = "Suhu Akhir adalah = ";
      welcome += String(suhu2);
      welcome += " dan kelembaban Akhir = ";
      welcome += String(kelem2);
      welcome += "\n";
      welcome += "Terimakasih\n";
      welcome += "Ingin Memulai Ulang?\n";
      welcome += "/start.\n";
      bot.sendMessage(chat_id, welcome, "");
      count = 0;
      String suhu22 = String(suhu2);
      String kelem22 = String(kelem2);
      kirim(suhu22, 'J', 3);
      kirim(kelem22, 'J', 4);
    }
    else {
      
    }
  }
}

void setup() {
  Serial.begin(115200);

  dht22.begin(); 
  pinMode(ledPin, OUTPUT);
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  #ifdef ESP32
    client.setCACert(TELEGRAM_CERTIFICATE_ROOT); // Add root certificate for api.telegram.org
  #endif
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi..");
  }
  // Print ESP32 Local IP Address
  Serial.println(WiFi.localIP());
  pinMode(hi,OUTPUT);
  pinMode(lo,OUTPUT);
  digitalWrite(hi,HIGH);
  digitalWrite(lo,LOW);
    if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3c)) {
    Serial.println(F("SSD1306 allocation failed"));
    for(;;); 
  }
  display.clearDisplay();
}
void loop() {
 // if (millis() > lastTimeBotRan + botRequestDelay)  {
    int numNewMessages = bot.getUpdates(bot.last_message_received + 1);

    while(numNewMessages) {
      //Serial.println("got response");
      handleNewMessages(numNewMessages);
      numNewMessages = bot.getUpdates(bot.last_message_received + 1);
    }
    //lastTimeBotRan = millis();
  //}
  if (ledState == false) {
    kosong();
  }
  if (ledState == true) {
    jalan(pilihan);
    //Serial.println(pilihan);
  }
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(1, 0);
  display.print("Kalibrator");
  display.setCursor(1, 10);
  display.print("Fetal Doppler");
  display.setCursor(1, 20);
  display.print("Ardian Maulana P R");
  display.setCursor(1, 30);
  display.print("012021050001");
  display.setCursor(1, 40);
  display.print("ITSPKU Muhammadiyah");
  display.setCursor(1, 50);
  display.print("Surakarta");
  display.display();
}
void jalan(int jumlah){
  if (jumlah > 0) {
    jumlahAngka = jumlah;
  } 
  if (ledState) {
    for (int i = 0; i < jumlahAngka/2; i++) {
      digitalWrite(ledPin, HIGH);
      delay(60000/jumlahAngka);
      digitalWrite(ledPin, LOW);
      delay(60000/jumlahAngka);
    }
    ledState = false;
    digitalWrite(ledPin, LOW);
  }




}
void kosong(){
  //
}

