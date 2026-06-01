#include <Arduino.h>
#include <WiFi.h>
#include <WebSocketsClient.h>
#include <ArduinoJson.h>

const char* ssid = "BANANASPLIT";
const char* password = "NeaMiSeriP0Wifiji";

int portNumber = 8811; // prkeo vrat 8811 se bo esp32 povezal na node.js strežnik

WebSocketsClient webSocket; // kreiramo objekt razreda WebSocketsClient

int trenutnoStanje; // trenutno stanje na našem vhodnem pinu (18)
String dataString; // za pošiljanje json sporočil
const int BUTTON_PIN = 18;

uint8_t LED1pin = 2; // 8-bitna celoštevilska spremenljivka

// koda, ki se izvede ob prejemu sporočila preko spletnega vtičnika 8811
void onWebSocketEvent(WStype_t type, uint8_t * payload, size_t lenght){
  switch (type){
    case WStype_TEXT:
    {
      // v tem delu prenešeni string z JSON sporočilom pretvorimo v JSON objekt
      // <256> določa kapaciteto objekta doc - StaticJsonDocument - 256 bytov
      StaticJsonDocument<256> doc;
      // deserializacija JSON dokumenta oz. sporočila
      // sporočilo bo shranjeno v spremenljivki doc
      DeserializationError error = deserializeJson(doc, payload); // payload je sporočilo s strani node.js strežnika

      // ali je razčlenjevanje uspelo?
      if(error){
        Serial.print(F("deserializeJson() - napaka"));
        Serial.println(error.c_str());
        return;
      }

      char tip[40]; // spremenljivka za besedo iz JSON strukture
      memset(tip, 0, 40); // izbrišemo vse vrednosti iz znakovnega niza tip
      strcpy(tip, doc["tipSporočila"]); // iz JSON strukture v spremenljivko tip kopiramo vrednost pod 
      // ključem "tipSporočila" | v našem primermu je tip="LED"

      if(strcmp(tip, "LED") == 0){ // če je tip sporočila "LED"
        int vrednost = doc["vrednost"]; // v spremenljivko vrednost zapišemo vrednost iz JSON strukture pod ključem "vrednost" | v našem primeru = 1
        int pin = doc["pin"]; // pin je enak 2 (v našem primeru)
        if(pin == 2){
          if(vrednost == 0){
            digitalWrite(2, 0); // na pin 2 zapišemo 0 - na pin 2 je vgrajena modra LED dioda
          }
          else if(vrednost == 1){
            digitalWrite(2, 1); // na pin 2 zapišemo 1
          }
        }
        else // default:
        {
          Serial.println("Neprepoznana vrednost v JSON sporočilu.");
        }

        break;

      } // konec if stavka, če je tip sporočila "LED"
    }
    default:
    break;
  } // konec switch stavka (po C++ standardu moramo obvezno imeti stavek default: break;)
}; // konec onWebSocketEvent

void setup() {
  // put your setup code here, to run once:
  
  WiFi.begin(ssid, password); // povežemo se na Wifi omrežje z imenom in geslom

  while (WiFi.status() != WL_CONNECTED) { // dokler se modul ne poveže na WiFi omrežje, ponavljamo zanko
    delay(500); // počakamo 500 ms preden preverimo stanje povezave znova
    Serial.println("Povezovanje z WiFi omrežjem..."); // izpišemo piko na serijski monitor, da vidimo, da se še vedno poskuša povezati
  }
  Serial.println("Povezava z WiFi omrežjem je vzpostavljena!"); // izpišemo sporočilo, ko je povezava uspešna
  Serial.print("Moj IP naslov je: ");
  Serial.println(WiFi.localIP()); // izpišemo IP naslov, ki ga je modul dobil od Wifi omrežja
  
  // ta del kode uporabimo kot indikator, da se je program prenesel na ESP32 modul, modra LED dioda bo dvakrat utripnila
  pinMode(LED1pin, OUTPUT); // pin (nožica) št. 2 bo uporabljen kot digitalni izhod (na nožici 2 je povezana vgrajena LD dioda na esp32)
  digitalWrite(LED1pin, HIGH); // na pin 2 zapišemo visoko vrednost (LED dioda se prižge)
  delay(250); // počakamo 250ms
  digitalWrite(LED1pin, LOW); // na pin 2 zapišemo nizko vrednost (LED dioda se ugasne)
  delay(250); // počakamo 250ms
  digitalWrite(LED1pin, HIGH); // na pin 2 zapišemo visoko vrednost (LED dioda se prižge)
  delay(250); // počakamo 250ms
  digitalWrite(LED1pin, LOW); // na pin 2 zapišemo nizko vrednost (LED dioda se ugasne)
  delay(250); // počakamo 250ms

  Serial.println(WiFi.localIP());
  Serial.println(WiFi.getMode());

  // poženemo WebSocket strežnik in določimo "callback" funkcijo, ki se izvede ob vsakem dogodku
  webSocket.begin("192.168.1.84", portNumber); // priključimo se na node.js strežnik na IP naslovu 192..., port 8811
  delay(1000);
  webSocket.onEvent(onWebSocketEvent);

}

void loop() {
  // put your main code here, to run repeatedly:
  // tu zapišemo kodo, ki se ponavljajoče izvaja, dokler je esp32 vklopljen
  webSocket.loop(); // spremlja komunikacijo na websocket-u
  trenutnoStanje = digitalRead(BUTTON_PIN); // beremo stanje na pinu 18
  Serial.println(trenutnoStanje);
  if(trenutnoStanje == HIGH){
    dataString = R"({"tipSporočila":"tipka", "pin":18, "vrednost":1})"; // R"()" nam omogoča enostaven vnos niza "literal"
    webSocket.sendTXT(dataString);
  }
  else{
    dataString = R"({"tipSporočila":"tipka", "pin":18, "vrednost":0})"; // R"()" nam omogoča enostaven vnos niza "literal"
    webSocket.sendTXT(dataString);
  }
  delay(4); // zakasnitev za stabilnost delovanja
}

