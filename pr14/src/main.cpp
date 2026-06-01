#include <Arduino.h>
#include <WiFi.h>
#include <WebSocketsClient.h>
#include <ArduinoJson.h>

const char* ssid ="BANANASPLIT";
const char* password = "NeaMiSeriP0Wifiji";

int portNumber = 8811; // preko vrat 8811 se bo esp32 povezal na node.js strežnik
WebSocketsClient webSocket; // ustvarimo objekt za delo s spletno vtičnico

String dataString; // za pošiljanje json sporočil

// na nožico 34 je priključen potenciometer 10k Ohm
// ADC pretvornik (Analog to Digital Converter) na esp32 modulih
// vrednost med 0V in 3,3V pretvorimo v vrednosti med 0 in 4095
// imamo 4096 vrednosti 2^12=4096 12-bitna natančnost ADC pretvornika
const int nozicaPotenciometra = 34; // št. nožice, ki je povezana s potenciometrom

int vrednostPotenciometra = 0; // spremenljiva, v katero bomo shranili vrednost, ki jo preberemo s potenc.

void setup() {
  // put your setup code here, to run once:
  
  Serial.begin(115200); // hitrost komunikacije preko serijskega protokola
  
  WiFi.begin(ssid, password); // povežemo se na Wifi omrežje z imenom in geslom

  while (WiFi.status() != WL_CONNECTED) { // dokler se modul ne poveže na WiFi omrežje, ponavljamo zanko
    delay(500); // počakamo 500 ms preden preverimo stanje povezave znova
    Serial.println("Povezovanje z WiFi omrežjem..."); // izpišemo piko na serijski monitor, da vidimo, da se še vedno poskuša povezati
  }

  Serial.println("Povezava z WiFi omrežjem je vzpostavljena!"); // izpišemo sporočilo, ko je povezava uspešna
  Serial.print("IP naslov esp32 modula je: ");
  Serial.println(WiFi.localIP()); // izpišemo IP naslov, ki ga je modul dobil od Wifi omrežja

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

  webSocket.begin("192.168.1.84", portNumber); // priključimo se na node.js strežnik na IP naslovu 192...

}

void loop() {
  // put your main code here, to run repeatedly:
  // tu zapišemo kodo, ki se ponavljajoče izvaja, dokler je esp32 vklopljen
  webSocket.loop(); // vzdržujemo povzeavo s strežnikom, preverjamo, če so npr. priškla sporočila, itd.

  vrednostPotenciometra = analogRead(nozicaPotenciometra); // preberemo vrednost s potenciometra in jo shranimo v spremenljivko
  Serial.println(vrednostPotenciometra); // izpišemo vrednost na serijski monitor oz. v terminal

  // ustvarimo json niz
  dataString = R"({"tipSporočila":"potenciometer", "pin":34, "vrednost":)"; // R"() nam omogoča enostaven vnos niza znakov "literal string"
  // brez potrebe po uporabi escape znakov, npr. za narekovaje
  dataString = dataString + String(vrednostPotenciometra) + "}"; // sestavimo json niz, ki ga bomo poslali na strežnik
  // vključno z vrednostjo potenciometra
  
  webSocket.sendTXT(dataString); // preko spletnega vtičnika pošljemo vrednost potenciometra v json obliki na strežnik
  
  // Serial.println(dataString);

  delay(50); // na 50 ms izpišemo vrednost potenciometra
}

