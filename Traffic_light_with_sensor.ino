//kode program arduino dengan lampu traffic light, LCD i2c 20x4, dan ultrasonic
// 20 februari 2025
// by Dava

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
LiquidCrystal_I2C lcd(0x27, 20, 4);

//deklarasi lampu traffic light
int red=11;
int green=13;
int yellow=12;

//deklarasi ultrasonic
const int TRIGPIN = 9;          
const int ECHOPIN = 10;

long timer;
int jarak;

//deklarasi LCD i2c, kaki SDA ke A4 arduino, SCL ke A5 arduino

void setup() {
pinMode(red,OUTPUT);
pinMode(yellow,OUTPUT);
pinMode(green,OUTPUT);
Serial.begin(9600);
pinMode(ECHOPIN, INPUT);
pinMode(TRIGPIN, OUTPUT);
lcd.begin();
lcd.backlight();
}

void loop() { 
  digitalWrite(TRIGPIN, LOW);                   
  delayMicroseconds(2);
  digitalWrite(TRIGPIN, HIGH);                  
  delayMicroseconds(10);
  digitalWrite(TRIGPIN, LOW);                   

  timer = pulseIn(ECHOPIN, HIGH);
  jarak = timer/58;
  delay(100);

  Serial.print(jarak);
  Serial.print(" cm");
  Serial.println();

if(jarak>15){
  digitalWrite(green,HIGH);
  digitalWrite(yellow,LOW);
  digitalWrite(red,LOW);
  lcd.setCursor(5, 1);
  lcd.print("Tetap Jaga");
  lcd.setCursor(4, 2);
  lcd.print("Keselamatan");
  delay(500);
  lcd.clear();

}else if(jarak>10){
  digitalWrite(green,LOW);
  digitalWrite(yellow,HIGH);
  digitalWrite(red,LOW);
  lcd.setCursor(6, 1);
  lcd.print("Hati-hati!");
  lcd.setCursor(5, 2);
  lcd.print("Jaga Jarak!");
  delay(500);
  lcd.clear();
  
}else {
  digitalWrite(green,LOW);
  digitalWrite(yellow,LOW);
  digitalWrite(red,HIGH);
  lcd.setCursor(8, 1);
  lcd.print("AWAS!!");  
  lcd.setCursor(7, 2);    
  lcd.print("BAHAYA!!");
  delay(500);
  lcd.clear();
    }
//  delay (100);
}
