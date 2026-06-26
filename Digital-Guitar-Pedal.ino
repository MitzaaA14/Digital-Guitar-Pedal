#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x3F, 16, 2);

const int btnInainte = 7;
const int btnInapoi = 13;
const int btnBypass = A2;
const int ledPin = 12;
const int iesirePin = 9;
const int potGain = A1;
const int chitaraPin = A0;

int efectCurent = 0;
bool esteBypass = true;
int stareAntInainte = HIGH;
int stareAntInapoi = HIGH;
int stareAntBypass = HIGH;

int gainCache = 512;
unsigned long ultimaCitire = 0;

bool gateDeschis = false;
unsigned long timpUltimSemnal = 0;

void setup() {
  pinMode(btnInainte, INPUT_PULLUP);
  pinMode(btnInapoi, INPUT_PULLUP);
  pinMode(btnBypass, INPUT_PULLUP);
  pinMode(ledPin, OUTPUT);
  pinMode(iesirePin, OUTPUT);

  ADCSRA = (ADCSRA & 0xF8) | 0x04;

  TCCR1B = (TCCR1B & 0b11111000) | 0x01;

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("   CHITARIDAS   ");
  lcd.setCursor(0, 1);
  lcd.print("  ROCK SYSTEM   ");
  delay(1500);
  actualizeazaEcran();
}

void loop() {
  if (millis() - ultimaCitire > 30) {
    ultimaCitire = millis();
    citesteButoane();
    gainCache = analogRead(potGain);
  }

  int semnalBrut = analogRead(chitaraPin);
  int centrat = semnalBrut - 512;
  int iesireAudio;

  if (esteBypass) {
    iesireAudio = semnalBrut >> 2;  // bypass simplu
  } else {
    int amplitudine = abs(centrat);
    
    if (amplitudine > 12) {
      gateDeschis = true;
      timpUltimSemnal = millis();
    } else if (amplitudine < 4 && (millis() - timpUltimSemnal > 100)) {
      gateDeschis = false;
    }
    
    if (!gateDeschis) {
      analogWrite(iesirePin, 128);
      return;
    }

    // EFECTE DISTINCTE
    if (efectCurent == 0) {
      // ===== CLEAN BOOST =====
      int gain = map(gainCache, 0, 1023, 1, 3);
      long iesire = (long)centrat * gain;
      iesire = constrain(iesire, -127, 127);
      iesireAudio = iesire + 128;
    } 
    else if (efectCurent == 1) {
      // ===== OVERDRIVE =====
      int gain = map(gainCache, 0, 1023, 4, 12);
      long amplificat = (long)centrat * gain;
      
      long iesire;
      if (amplificat > 80) {
        iesire = 80 + ((amplificat - 80) >> 2); 
        if (iesire > 115) iesire = 115;
      } else if (amplificat < -80) {
        iesire = -80 + ((amplificat + 80) >> 2);
        if (iesire < -115) iesire = -115;
      } else {
        iesire = amplificat;
      }
      iesireAudio = iesire + 128;
    } 
    else {
      // ===== FUZZ =====
      int gain = map(gainCache, 0, 1023, 20, 80);
      long amplificat = (long)centrat * gain;
      
      int iesire;
      if (amplificat > 20) iesire = 110;
      else if (amplificat < -20) iesire = -110;
      else iesire = amplificat * 5;
      
      iesireAudio = iesire + 128;
    }
  }

  iesireAudio = constrain(iesireAudio, 0, 255);
  analogWrite(iesirePin, iesireAudio);
}

void citesteButoane() {
  int stareAcumInainte = digitalRead(btnInainte);
  if (stareAcumInainte == LOW && stareAntInainte == HIGH) {
    efectCurent++;
    if (efectCurent > 2) efectCurent = 0;
    actualizeazaEcran();
  }
  stareAntInainte = stareAcumInainte;

  int stareAcumInapoi = digitalRead(btnInapoi);
  if (stareAcumInapoi == LOW && stareAntInapoi == HIGH) {
    efectCurent--;
    if (efectCurent < 0) efectCurent = 2;
    actualizeazaEcran();
  }
  stareAntInapoi = stareAcumInapoi;

  int stareAcumBypass = digitalRead(btnBypass);
  if (stareAcumBypass == LOW && stareAntBypass == HIGH) {
    esteBypass = !esteBypass;
    actualizeazaEcran();
  }
  stareAntBypass = stareAcumBypass;

  digitalWrite(ledPin, esteBypass ? LOW : HIGH);
}

void actualizeazaEcran() {
  lcd.clear();
  if (esteBypass) {
    lcd.setCursor(0, 0);
    lcd.print("STATUS: BYPASS");
    lcd.setCursor(0, 1);
    lcd.print("Sunet Curat amp");
  } else {
    lcd.setCursor(0, 0);
    lcd.print("EFECT ACTIVAT:");
    lcd.setCursor(0, 1);
    if (efectCurent == 0) lcd.print("> Clean Boost");
    if (efectCurent == 1) lcd.print("> Overdrive");
    if (efectCurent == 2) lcd.print("> Garage Fuzz");
  }
}