#include <Arduino.h>

// na nožico 34 je priključen potenciometer 10k Ohm
// ADC pretvornik (Analog to Digital Converter) na esp32 modulih
// vrednost med 0V in 3,3V pretvorimo v vrednosti med 0 in 4095
// imamo 4096 vrednosti 2^12=4096 12-bitna natančnost ADC pretvornika
const int nozicaPotenciometra = 34; // št. nožice, ki je povezana s potenciometrom

int vrednostPotenciometra = 0; // spremenljiva, v katero bomo shranili vrednost, ki jo preberemo s potenc.

void setup() {
  // put your setup code here, to run once:
  
  Serial.begin(115200); // hitrost komunikacije preko serijskega protokola
  
  // ta del kode uporabimo kot indikator, da se je program prenesel na ESP32 modul, modra LED dioda bo dvakrat utripnila
  pinMode(2, OUTPUT); // pin (nožica) št. 2 bo uporabljen kot digitalni izhod (na nožici 2 je povezana vgrajena LD dioda na esp32)
  digitalWrite(2, HIGH); // na pin 2 zapišemo visoko vrednost (LED dioda se prižge)
  delay(250); // počakamo 250ms
  digitalWrite(2, LOW); // na pin 2 zapišemo nizko vrednost (LED dioda se ugasne)
  delay(250); // počakamo 250ms
  digitalWrite(2, HIGH); // na pin 2 zapišemo visoko vrednost (LED dioda se prižge)
  delay(250); // počakamo 250ms
  digitalWrite(2, LOW); // na pin 2 zapišemo nizko vrednost (LED dioda se ugasne)
  delay(250); // počakamo 250ms

}

void loop() {
  // put your main code here, to run repeatedly:
  // tu zapišemo kodo, ki se ponavljajoče izvaja, dokler je esp32 vklopljen
  vrednostPotenciometra = analogRead(nozicaPotenciometra); // preberemo vrednost s potenciometra in jo shranimo v spremenljivko
  Serial.println(vrednostPotenciometra); // izpišemo vrednost na serijski monitor oz. v terminal

  delay(50); // na 50 ms izpišemo vrednost potenciometra
}

