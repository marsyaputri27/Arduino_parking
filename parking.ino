#include <Servo.h>

#define TRIG_PIN 11
#define ECHO_PIN 12
#define SERVO_PIN 9

Servo servoMotor;
long duration; // harus long karena bisa saja nilainya panjang, biar tidak mikro detik aja 
int distance;// nah ini itu untuk hasil hitung dengan satuan cm

bool gateOpen = false;   // status plang (global)

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT); // pemici
  pinMode(ECHO_PIN, INPUT);// pemantul
  servoMotor.attach(SERVO_PIN);
  servoMotor.write(0); // awalnya tertutup
  Serial.println("Sistem parkir siap. Tekan ENTER untuk membuka plang.");
}

void loop() {
  // cek perintah dari laptop
  if (Serial.available()) {
    String command = Serial.readStringUntil('\n');
    command.trim(); // buang spasi dan \r\n

    if (command == "OPEN") {
      Serial.println("Membuka plang...");
      servoMotor.write(90);   // buka
      gateOpen = true;        // tandai plang sedang terbuka
      delay(3000);            // tahan 3 detik biar jelas kebuka
    }
  }

  // cek sensor ultrasonik hanya kalau plang sedang terbuka
  if (gateOpen) {
    distance = readUltrasonic();
    if (distance > 0 && distance < 10) { // nah ini dari jarak 1-9 cm
      Serial.println("Kendaraan terdeteksi, menutup plang...");
      servoMotor.write(0);   // tutup
      gateOpen = false;      // update status jadi tertutup
      delay(1000);
    }
  }
}

int readUltrasonic() { //nah ini digunakan untuk mengukur jarak dalam bentuk cm
  digitalWrite(TRIG_PIN, LOW); // nh ini itu maksudnya gini kan awalnya dia mati dulu trus idup lagi buat cari benda di depannya nah setelah itu mati lagi 
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  duration = pulseIn(ECHO_PIN, HIGH, 30000); // delay program
  int dist = duration * 0.034 / 2;
  // nah mengubah milidetik ke cm, jadi gini kan sensor mengirim sinyal sensor nah itu dah pas sensor menerima sinyal sensor jadinya bukan dalam bentuk cm sensor menerima nya tapi dalam milidetik nah dari milidetik kita pakek rumus jarak gitu 
  
  return dist;
}
