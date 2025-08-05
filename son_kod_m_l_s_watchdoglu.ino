#include <dht.h>
#include <avr/wdt.h>  // Watchdog Timer kütüphanesi
#define dataPin 2 // Defines pin number to which the sensor is connected
#define red 3
#define green 4
#define buzzer 5
dht DHT; // Creats a DHT object

unsigned long previousMillis = 0;
const long interval = 3000; // 3 saniye (ms cinsinden)


void setup()
{
  pinMode(dataPin,INPUT);
  pinMode(red,OUTPUT);
  pinMode(green,OUTPUT);
  pinMode(buzzer,OUTPUT);
  Serial.begin(9600);

 // Watchdog Timer 8 saniyeye ayarlanır (maksimum)
  wdt_enable(WDTO_4S);
}
void loop() {
  unsigned long currentMillis = millis();
  
  // Her 3 saniyede bir ölçüm yap
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;

      wdt_reset(); // Watchdog'u sıfırla

  DHT.read22(dataPin);
 
  Serial.print((float)DHT.humidity,2);
  Serial.print(",");
 
 
  Serial.print((float)DHT.temperature,2);
  Serial.println();
  
   if((float)DHT.temperature >=30){
    digitalWrite(red,HIGH);
    digitalWrite(green,LOW);
    digitalWrite(buzzer,HIGH);
    //delay(1000);

  }
  else{
    digitalWrite(red,LOW);
    digitalWrite(green,HIGH);
    digitalWrite(buzzer,LOW);
  }
  
 wdt_reset();
//  delay(3000);
  }


}

