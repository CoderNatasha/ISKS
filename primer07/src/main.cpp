#include <Arduino.h>
#include <Wifi.h>
#include <WebServer.h>
#include <WiFiAP.h>

const char* ssid = "esp32_1"; // ime esp32 modula kot WiFi dostopne točke (SSID - Service Set Identifier)
const char* password = "12345678";

// ustvarimo objekt razreda WebServer, port 80 je prednastavljeni port za HTTP strežnike
WebServer server(80); // objekt server razreda WebServes (http port 80)

// Spletno stran spravimo v spremenljivko HTML, ki je shranjena v flash pomnilniku (PROGMEM) in ne v RAM-u, da prihranimo dragoceni RAM pomnilnik na esp32 modulu
const char HTML[] PROGMEM = R"rawliteral(
<!doctype html>
<html lang="sl">
  <head>
    <meta charset="UTF-8" />
    <meta name="viewport" content="width=device-width, initial-scale=1.0" />
    <title>esp32</title>
  </head>
  <body>
    <h1>Esp32 kot WiFi dostopna točka - Access Point AP!</h1>
  </body>
</html>
)rawliteral"; // spletno stran shranimo v spremenljivko HTML (med 2 oklepaja)

// tu določimo, kaj se zgodi, če uporabnik vpiše korenski ("root") naslov našega strežnika
// na esp32 moduli (npr. http//192.168.1.78/) - request "/" pomeni korenski naslov
void handle_root() {
  server.send(200, "text/html; charset=UTF-8", HTML); // pošljemo HTTP odgovor s statusno kodo 200 (OK), vsebino tipa "text/html" in spletno stranjo
  // strežnik klientu (Chrome, firefox...) pošlje kot odziv, t.j. response string "Pozdravljen svet...",
  // koda 200 predstavlja standardni odzov na uspešno HTTP zahtevo ("request")
}


void setup() {
  // put your setup code here, to run once:
  // tu zapišemo kodo za nastavitve, koda bo izvedena le enkrat, ko se naprava zažene
  
  Serial.begin(115200); // nastavimo hitrost serijske komunikacije na 115200 bitov/s

  // vzpostavitev programske dostopne točke - "Soft Access Point AP"
  // software enabled access point, npr. računalnik, ki ni bil zasnovan kot WiFi dostopna točka
  // postane z ustreznim programjem dostopna točka
  // esp32 se spremeni v dostopno točko, na katero se lahko povežejo drugi WiFi klienti
  // np prenosnik, pametni telefon, tablica...
  WiFi.softAP(ssid, password); // vzpostavimo wifi dostopno točki

  // izpišemo IP naslov
  Serial.println("Vzpostavitev programske dostopne točke na esp32 modulu.");
  Serial.print("IP naslov esp32 dostopne točke: ");
  Serial.println(WiFi.softAPIP()); // prednastavljeni IP naslov esp32 dostopne točke je 192.168.4.1

  server.on("/", handle_root); // ko vpišemo IP naslov, na koncu "/" v brskalnik in pritisnemo Enter, tedaj
  // strežnik na esp32 modulu dobi zahtevo "request" "/" in izvede se funkcija handle_root(), ki smo jo definirali zgoraj
  server.begin(); // zaženemo strežnik na modulu, ki posluža na portu 80 in čaka na zahteve ("request") od klientov
  // npr. brskalnika Chrome

  // ta del kode uporabimo kot indikator, da se je program prenesel na ESP32 modul, modra LED dioda bo dvakrat utripnila
  pinMode(2, OUTPUT); // pin (nožica) št. 2 bo uporavljen kot digitalni izhod (na nožici 2 je povezana vgrajena LD drioda na esp32)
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
  server.handleClient(); // preverimo, če je prišla kakšna zahteva ("request") od klienta (npr. brsklanika) in če je,
  // tedaj jo obdelamo in pošljemo ustrezen odgovor ("response")
}

