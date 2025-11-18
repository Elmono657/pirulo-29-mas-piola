#include <Arduino.h>
#include <LiquidCrystal.h>
#include <TimerOne.h>


#define POT A0
#define BTN_START 2
#define BTN_STOP 3
#define LED 13


LiquidCrystal lcd(7, 6, 5, 4, 9, 8);


volatile bool hornoEncendido = false;
volatile bool tick = false;
unsigned int tiempoAjustado = 0; // en segundos
unsigned int tiempoRestante = 0;


void contarTiempo() {
  if (hornoEncendido) {
    tick = true;
  }
}

void setup() {
  pinMode(POT, INPUT);
  pinMode(BTN_START, INPUT_PULLUP);
  pinMode(BTN_STOP, INPUT_PULLUP);
  pinMode(LED, OUTPUT);
  
  lcd.begin(16, 2);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Horno: Apagado");


  Timer1.initialize(1000000); 
  Timer1.attachInterrupt(contarTiempo);

  Serial.begin(9600);
}

void loop() {

  if (!hornoEncendido) {
    int valorPot = analogRead(POT);
    tiempoAjustado = map(valorPot, 0, 1023, 0, 300); 
    
    lcd.setCursor(0, 1);
    lcd.print("Tiempo: ");
    lcd.print(tiempoAjustado);
    lcd.print("s    "); 
    
   
    if (digitalRead(BTN_START) == LOW && tiempoAjustado > 0) {
      hornoEncendido = true;
      tiempoRestante = tiempoAjustado;
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Horno: Encendido");
      delay(300);
    }
  } 
  else {
  
    digitalWrite(LED, HIGH);

   
    if (digitalRead(BTN_STOP) == LOW) {
      detenerHorno();
      delay(300);
    }

   
    if (tick) {
      tick = false;
      if (tiempoRestante > 0) {
        tiempoRestante--;
      } else {
        detenerHorno();
      }

    
      lcd.setCursor(0, 1);
      lcd.print("Restante: ");
      lcd.print(tiempoRestante);
      lcd.print("s   ");
    }
  }
}

void detenerHorno() {
  hornoEncendido = false;
  digitalWrite(LED, LOW);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Horno: Apagado");
}