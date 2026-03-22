#include <IRremote.h>
#include <Servo.h>

#define IR_PIN 2

#define led_sabit 3
#define led_geri 4

#define IN1 8
#define IN2 9
#define ENA 5

#define SERVO_PIN 6

Servo direksiyon;

unsigned long lastTime = 0;
const unsigned long debounceDelay = 100;

unsigned long ileri = 0xE718FF00;
unsigned long geri = 0xAD52FF00;
unsigned long sol = 0xF708FF00;
unsigned long sag = 0xA55AFF00;
unsigned long ok = 0xE619FF00;
unsigned long yonsifir = 0xE31CFF00;

void setup() {
  Serial.begin(9600);

  IrReceiver.begin(IR_PIN, ENABLE_LED_FEEDBACK);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENA, OUTPUT);

  pinMode(led_sabit, OUTPUT);
  pinMode(led_geri, OUTPUT);

  digitalWrite(led_sabit, HIGH);

  digitalWrite(ENA, HIGH);

  direksiyon.attach(SERVO_PIN);
  direksiyon.write(160);
}

void loop() {
  if (IrReceiver.decode()) {
    unsigned long kod = IrReceiver.decodedIRData.decodedRawData;

    if (kod != 0xFFFFFFFF && kod != 0) {

      unsigned long current = millis();
      if (current - lastTime > debounceDelay) {
        lastTime = current;

        Serial.println(kod, HEX);

        if (kod == ileri) ileriGit();
        else if (kod == geri) geriGit();
        else if (kod == sol) direksiyon.write(145);
        else if (kod == sag) direksiyon.write(175);
        else if (kod == ok) dur();
        else if (kod == yonsifir) direksiyon.write(160);
      }
    }

    IrReceiver.resume();
  }
}

void ileriGit() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  digitalWrite(led_geri, LOW);
}

void geriGit() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);

  digitalWrite(led_geri, HIGH);
}

void dur() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);

  digitalWrite(led_geri, LOW);
