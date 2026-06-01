#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include <WebSocketsServer.h>

const char* ssid = "BANANASPLIT";
const char* password = "NeaMiSeriP0Wifiji";

// ustvarimo objekt razreda WebServer, port 80 je prednastavljeni port za HTTP strežnike
WebServer server(80); // objekt server razreda WebServes (http port 80)

// na vratih 81 ustvarimo strežnik spletnih vtičnikov - WebSocketsServer, ki zagotavlja permanentno dvosmerno komunikacijo
// med klientom (npr brskalnikom Chrome) in strežnikom na esp32 modulu, kar omogoča, da lahko strežnik pošilja podatke klientu
// tudi brez zahteve ("request") od klienta

WebSocketsServer webSocket = WebSocketsServer(81); // objekt webSocket razreda WebSocketsServer (wesocket port 81)

uint8_t LED1pin = 2; // 8-bitna celoštevilska spremenljivka
bool LED1status = LOW; // +logična spremeljivka, ki hrani stanje LED1, low-ugasnjena, HIGH-prižgana

const char HTML[] PROGMEM = R"rawliteral(
<!doctype html>
<html lang="en">
  <head>
    <meta charset="UTF-8" />
    <meta name="viewport" content="width=device-width, initial-scale=1.0" />
    <title>Document</title>
  </head>
  <body>
    <h2>Primer s spletnim vtičnikom WebSocket</h2>
    <button onclick="prižgi()">Prižgi LED</button>
    <button onclick="ugasni()">Ugasni LED</button>
    <script>
      let povezava = new WebSocket("ws://192.168.1.78:81/");

      function prižgi() {
        povezava.send('1');
      }
      function ugasni() {
        povezava.send('0');
      }
    </script>
  </body>
</html>
)rawliteral"; // spletno stran shranimo v spremenljivko HTML (med 2 oklepaja)

// tu določimo, kaj se zgodi, če uporabnik vpiše korenski ("root") naslov našega strežnika
// na esp32 moduli (npr. http//192.168.1.78/) - request "/" pomeni korenski naslov
void handle_root() {
  server.send(200, "text/html; charset=UTF-8", HTML); // pošljemo HTTP odgovor s statusno kodo 200 (OK), vsebino tipa "text/html" in spletno stranjo
  // strežnik klientu (Chrome, firefox...) pošlje kot odziv, t.j. response string "Pozdravljen svet...",
  // koda 200 predstavlja standardni odziv na uspešno HTTP zahtevo ("request")
}

// ***********************************************************************************************************************************
// definicija funkcije onWebSocketEvent, ki se izvede kadarkoli dobimo sporočilo preko spletnega vtičnika
// t.j. preko WebSocket-a (oz. se dogodi dogodek - "event" na spletnem vtičniku WebSocket-u)
// ***********************************************************************************************************************************

void onWebSocketEvent(uint8_t num, WStype_t type, uint8_t * payload, size_t length) {
  // določimo funkcionalnost glede na tip dogodka na spletnem vtičniku (WebSocket-u)
  switch(type) {
    case WStype_CONNECTED: // če je tip dogodka "WStype_CONNECTED", tedaj se je klient (npr. brkalnik Chrome) povezal na spletni vtičnik WebSocket na modulu esp32
    {
      IPAddress ip = webSocket.remoteIP(num); // dobimo IP naslov klienta, ki se je povezal
      Serial.printf("[%u] Klient povezan z IP: %d.%d.%d.%d\n", num, ip[0], ip[1], ip [2], ip[3]); // izpišemo
      // sporočilo na serijski monitor, da vidimo, da se je klient povezal in njegov IP naslov
    }
    break;
    
    case WStype_DISCONNECTED: // če je tip dogodka "WStype_DISCONNECTED", tedaj se je klient (npr. brskalnik Chrome) odklopil od spletnega vtičnika WebSocket na esp32 modulu
    {
      Serial.printf("[%u] Klient odklopljen!\n", num); // izpišemo sporočilo na serijski monitor, da vidimo, da se je klient odklopil
    }
    break;

    case WStype_TEXT: // če je tip dogodka "WStype_TEXT", tedaj smo preko spletnega vtičnika WebSocket na esp32 modulu
    // prejeli besedilno sporočilo od klienta (npr. brskalnika Chrome)
    {
      Serial.printf("[%u] Prejeto besedilno sporočilo: %s\n", num, payload); // izpišemo sporočilo na serijski monitor, da vidimo,
      // da smo prejeli besedilno sporočilo in kakšna je njegova vsebina
      String besedilo = String((char) payload[0]); // prvi znak prejetega sporočila shranimo v spremenljivko besedilo, ki je tipa String

      Serial.println("Prejeti prvi znak sporočila je: " + besedilo);
      if (besedilo == "1") { // če je prejeti prvi znak sporočila "1", tedaj vklopimo LED diodo
        digitalWrite(LED1pin, HIGH); // na pon 2 zapišemo visoko vrednost (LED dioda se prižge)
      }
      else if (besedilo == "0") {
        digitalWrite(LED1pin, LOW); // na pon 2 zapišemo nizko vrednost (LED dioda se ugasne)
      }
    }

    default:
      break;
  } // KONEC switch stavka
} // KONEC funkcije onWebSocketEvent

void setup() {
  // put your setup code here, to run once:
  // tu zapišemo kodo za nastavitve, koda bo izvedena le enkrat, ko se naprava zažene
  Serial.begin(115200); // nastavimo hitrost serijske komunikacije na 115200 bitov/s
  WiFi.begin(ssid, password); // povežemo se na Wifi omrežje z imenom in geslom

  while (WiFi.status() != WL_CONNECTED) { // dokler se modul ne poveže na WiFi omrežje, ponavljamo zanko
    delay(500); // počakamo 500 ms preden preverimo stanje povezave znova
    Serial.println("Povezovanje z WiFi omrežjem..."); // izpišemo piko na serijski monitor, da vidimo, da se še vedno poskuša povezati
  }
  Serial.println("Povezava z WiFi omrežjem je vzpostavljena!"); // izpišemo sporočilo, ko je povezava uspešna
  Serial.print("Moj IP naslov je: ");
  Serial.println(WiFi.localIP()); // izpišemo IP naslov, ki ga je modul dobil od Wifi omrežja

  server.on("/", handle_root); // ko vpišemo IP naslov, na koncu "/1" v brskalnik in pritisnemo Enter, tedaj
  // strežnik na esp32 modulu dobi zahtevo "request" "/" in izvede se funkcija handle_root(), ki smo jo definirali zgoraj
  
  server.begin(); // zaženemo strežnik na modulu, ki posluža na portu 80 in čaka na zahteve ("request") od klientov
  // npr. brskalnika Chrome
  Serial.println("HTTP strežnik je zagnan."); // izpišemo sporočilo, da je strežnik zagnan

  // poženemo WebSocket strežnik in določimo funkcijo onWebSocketEvent, ki se izvede kadarkoli dobimo spoorčilo preko spletnega
  // vtičnika WebSocket-a
  webSocket.begin(); // zaženemo WebSocket spletni strežnik, ki posluša na portu 81
  Serial.println("WebSocket strežnik je zagnan."); // izpišemo, da je websocket strežnik zagnan
  webSocket.onEvent(onWebSocketEvent); // kdarkoli se bo dogodil določen dogodek preko spletnega vtičnika WebSocket-a, bomo
  // izvedli funkcijo onWebSocketEvent, ki je definirana zgoraj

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
  server.handleClient(); // preverimo, če je prišla kakšna zahteva ("request") od klienta (npr. brsklanika) in če je,
  // tedaj jo obdelamo in pošljemo ustrezen odgovor ("response")

  webSocket.loop(); // poslušamo na spletnem vtičniku 81 (WebSocket-u) za podatke in dogodke
}

