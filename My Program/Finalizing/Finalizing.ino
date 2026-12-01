/*
 * Project Name: Smart Dustbin with Ultrasonic Sensor and Servo
 *
 * Project Description: 
 * Build a smart dustbin that opens automatically using an ultrasonic sensor and an Arduino UNO. 
 * The dustbin lid opens when an object is detected within 20 cm and closes after 3.5 seconds.
 *
 * License: GPL3+
 * This project is licensed under the GNU General Public License v3.0 or later.
 * You are free to use, modify, and distribute this software under the terms
 * of the GPL, as long as you preserve the original license and credit the original
 * author.
 * 
 *
 * Copyright (C) 2024  Budi Hsn D.
 *
 *
 * Code Created By: Budi Hsn D.
 * Last Modified On: November, 2026
 * Version: 1.1
 *
 */


#include <Servo.h>                  // Includes the Servo library
#include "SoftwareSerial.h"         // Includes SoftwareSerial
#include "DFRobotDFPlayerMini.h"    // Includes DFPlayer Mini

Servo servo;
int trig = 3;                       // Pin untuk triggering sensor ultrasonic
int echo = 2;                       // Pin untuk penerimaan sinyal echo
int servoPin = 9;                   // Pin untuk mengontrol motor servo

//Gunakan pin 11 dan 12 untuk berkomunikasi dengan DFMini Player

long Duration, Distance, Average;   //Tipe data duration, distance, average dengan long
long aver[3];                       //Larik untuk perhitungan rata-rata jarak

static const uint8_t PIN_MP3_TX   = 11;   //Set pin 11 ke TX
static const uint8_t PIN_MP3_RX   = 12;   //Set pin 12 ke RX
SoftwareSerial softwareSerial(PIN_MP3_RX, PIN_MP3_TX);
DFRobotDFPlayerMini player;               //ganti nama DFPlayer Mini menjadi player

void setup() {
  //Inisialisasi data baudrate untuk komunikasi via USB Debugging
  Serial.begin(9600);

  //Inisialisasi data baudrate untuk komunikasi ke DFMini Player
  softwareSerial.begin(9600);

  //Memulai komunikasi dengan DFMini Player
  if(player.begin(softwareSerial)){     //jika komunikasi dengan DFMini Player berhasil
    Serial.println("OK");               //Maka kirimkan pesan "OK" melalui serial komunikasi

    player.volume(30);                  //set volume suara ke maksimum. range volume dari 0 ke 30
    player.play(1);                     //play mp3 pertama di dalam mikro SD
  }else{
    Serial.println("Komunikasi ke DFPlayer Mini Gagal!...");  //tampilkan pesan gagal
  }

  servo.attach(servoPin);
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);
  servo.write(0);           //set posisi motor servo ke posisi tutup
  delay(100);
  servo.detach();           //lepaskan data ke motor servo
}

void measure() {
  digitalWrite(trig, LOW);    
  delayMicroseconds(5);
  digitalWrite(trig, HIGH);
  delayMicroseconds(15);
  digitalWrite(trig, LOW);
  Duration = pulseIn(echo, HIGH);     //pengukuran diambil sewaktu echo berlogika HIGH
  Distance = (Duration / 2) / 29.1;   //Konversi hasil pengukuran jarak ke satuan CM
}

void loop() {
  for (int i = 0; i <= 2; i++) { 
    measure();                  
    aver[i] = Distance;         //store data hasil pengukuran
    delay(10);
  }
  
  Distance = (aver[0] + aver[1] + aver[2]) / 3; //kalkulasi setiap store data hasil pengukuran untuk diambil rata-rata jarak pengukuran
  Serial.println(Distance);

  if (Distance <= 50) {        //jika jarak diukur dibawah 50 CM
    servo.attach(servoPin);    //Aktifkan kembali pin motor servo untuk selanjutnya dilakukan pengukuran data
    servo.write(90);           //Buka penutup
    player.play(2);            //Putar MP3 ke 2
    delay(5000);               //Tahan penutup pada posisi terbuka selama 5 detik
    servo.write(0);            //Tutup kembali
    player.play(3);            //Putar MP3 ke 3
    delay(1500);               //Tunda selama 1,5 detik
    servo.detach();            //Lepaskan kembali data ke motor servo untuk menghemat daya
  }
}

//Selesai ("u")