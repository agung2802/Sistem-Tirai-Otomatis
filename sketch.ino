#define BLYNK_TEMPLATE_ID "TMPL6IJ1tmNAf"
#define BLYNK_TEMPLATE_NAME "Tirai Otomatis"
#define BLYNK_AUTH_TOKEN "ucye4NcLFTTmXo6ZIXoXAogwKweTQRp8"

#include <ESP32Servo.h>
#include <WiFi.h>
#include <BlynkSimpleEsp32.h>

char ssid[] = "Wokwi-GUEST";
char pass[] = "";

#define SERVO_PIN 18     // GPIO18
#define LDR_PIN 35  // Ganti dengan pin yang sesuai pada ESP32

Servo myServo;

bool manualMode = false;
int manualCommand = 0;
int batasCahaya = 2000;

BLYNK_WRITE(V1) {
  if (param.asInt() == 1){
    manualMode = true;
  } else {
    manualMode = false;
  }
}

BLYNK_WRITE(V0) {
  manualCommand = param.asInt();
}

void setup() {
  Serial.begin(9600);
  pinMode(LDR_PIN, INPUT);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  myServo.setPeriodHertz(50);            // Frekuensi servo
  myServo.attach(SERVO_PIN, 500, 2400);  // Sinyal PWM min/max

  myServo.write(0); // Posisi awal (tertutup)
}

void loop() {
  Blynk.run();
  // Membaca nilai intensitas cahaya dari sensor LDR
  int lightIntensity = analogRead(LDR_PIN);


  Blynk.virtualWrite(V2, lightIntensity);

  // Logika kontrol tirai
  if (manualMode) {
    Serial.println("Mode blynk");
    if (manualCommand == 1) {
      myServo.write(90); // Buka tirai
      
    } else {
      myServo.write(0);  // Tutup tirai
    }
  } else {
    // Menampilkan nilai intensitas cahaya ke Serial Monitor
    Serial.println("Mode Otomatis");
    Serial.print("Intensitas Cahaya: ");
    Serial.println(lightIntensity);
    if (lightIntensity > batasCahaya) {
      myServo.write(0);  // Terlalu terang → tutup
    } else {
      myServo.write(90); // Redup → buka
    }
  }
  
  delay(1000);  // Delay 1 detik sebelum membaca intensitas cahaya berikutnya
}
