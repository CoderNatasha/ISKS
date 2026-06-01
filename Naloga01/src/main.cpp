#include <Arduino.h>
#include <Wifi.h>
#include <WebServer.h>

const char* ssid = "BANANASPLIT";
const char* password = "NeaMiSeriP0Wifiji";

// ustvarimo objekt razreda WebServer, port 80 je prednastavljeni port za HTTP strežnike
WebServer server(80); // objekt server razreda WebServes (http port 80)

uint8_t LED1pin = 2; // 8-bitna celoštevilska spremenljivka
bool LED1status = LOW; // +logična spremeljivka, ki hrani stanje LED1, low-ugasnjena, HIGH-prižgana

uint8_t LED2pin = 5;
bool LED2status = LOW;

uint8_t LED3pin = 18;
bool LED3status = LOW; 

const char HTML[] PROGMEM = R"rawliteral(
<!doctype html>
<html lang="sl">
  <head>
    <meta charset="UTF-8" />
    <style>
      html {
        font-family: Arial, Helvetica;
        text-align: center;
      }
      body {
        margin-top: 50px;
      }
      h1 {
        color: #444444;
        margin: 50px auto 30px;
      }
      h3 {
        color: #444444;
        margin-bottom: 50px;
      }
      .gumb {
        background-color: #3498db;
        display: block;
        width: 200px;
        color: white;
        padding: 13px 30px;
        text-decoration: none;
        font-size: 25px;
        margin: 0px auto 35px;
        border-radius: 5px;
        cursor: pointer;
        border: none;
      }
      .gumbz {
        background-color: #2dcf73;
        display: block;
        width: 200px;
        color: white;
        padding: 13px 30px;
        text-decoration: none;
        font-size: 25px;
        margin: 0px auto 35px;
        border-radius: 5px;
        cursor: pointer;
        border: none;
      }
      .gumbr {
        background-color: #d8392e;
        display: block;
        width: 200px;
        color: white;
        padding: 13px 30px;
        text-decoration: none;
        font-size: 25px;
        margin: 0px auto 35px;
        border-radius: 5px;
        cursor: pointer;
        border: none;
      }
    </style>
    <meta name="viewport" content="width=device-width, initial-scale=1.0" />
    <title>Esp32</title>
  </head>
  <body>
    <h1>Esp32 spletni strežnik</h1>
    <a class="gumb" href="/1">Modra ON</a>
    <a class="gumb" href="/0">Modra OFF</a>
    <a class="gumbr" href="/3">Rdeča ON</a>
    <a class="gumbr" href="/2">Rdeča OFF</a>
    <a class="gumbz" href="/5">Zelena ON</a>
    <a class="gumbz" href="/4">Zelena OFF</a>
    <p>HTTP strežnik je zagnan.</p>
  </body>
</html>
)rawliteral"; // spletno stran shranimo v spremenljivko HTML (med 2 oklepaja)

const char HTML1[] PROGMEM = R"rawliteral(
<!doctype html>
<html lang="sl">
  <head>
    <meta charset="UTF-8" />
    <style>
      html {
        font-family: Arial, Helvetica;
        text-align: center;
      }
      body {
        margin-top: 50px;
      }
      h1 {
        color: #444444;
        margin: 50px auto 30px;
      }
      h3 {
        color: #444444;
        margin-bottom: 50px;
      }
      .gumb {
        background-color: #3498db;
        display: block;
        width: 200px;
        color: white;
        padding: 13px 30px;
        text-decoration: none;
        font-size: 25px;
        margin: 0px auto 35px;
        border-radius: 5px;
        cursor: pointer;
        border: none;
      }
        .gumbz {
        background-color: #2dcf73;
        display: block;
        width: 200px;
        color: white;
        padding: 13px 30px;
        text-decoration: none;
        font-size: 25px;
        margin: 0px auto 35px;
        border-radius: 5px;
        cursor: pointer;
        border: none;
      }
      .gumbr {
        background-color: #d8392e;
        display: block;
        width: 200px;
        color: white;
        padding: 13px 30px;
        text-decoration: none;
        font-size: 25px;
        margin: 0px auto 35px;
        border-radius: 5px;
        cursor: pointer;
        border: none;
      }
    </style>
    <meta name="viewport" content="width=device-width, initial-scale=1.0" />
    <title>Esp32</title>
  </head>
  <body>
    <h1>Esp32 spletni strežnik</h1>
    <a class="gumb" href="/1">Modra ON</a>
    <a class="gumb" href="/0">Modra OFF</a>
    <a class="gumbr" href="/3">Rdeča ON</a>
    <a class="gumbr" href="/2">Rdeča OFF</a>
    <a class="gumbz" href="/5">Zelena ON</a>
    <a class="gumbz" href="/4">Zelena OFF</a>
    <p>HTTP strežnik je zagnan.</p>
  </body>
</html>
)rawliteral";

const char HTML0[] PROGMEM = R"rawliteral(
<!doctype html>
<html lang="sl">
  <head>
    <meta charset="UTF-8" />
    <style>
      html {
        font-family: Arial, Helvetica;
        text-align: center;
      }
      body {
        margin-top: 50px;
      }
      h1 {
        color: #444444;
        margin: 50px auto 30px;
      }
      h3 {
        color: #444444;
        margin-bottom: 50px;
      }
      .gumb {
        background-color: #3498db;
        display: block;
        width: 200px;
        color: white;
        padding: 13px 30px;
        text-decoration: none;
        font-size: 25px;
        margin: 0px auto 35px;
        border-radius: 5px;
        cursor: pointer;
        border: none;
      }
        .gumbz {
        background-color: #2dcf73;
        display: block;
        width: 200px;
        color: white;
        padding: 13px 30px;
        text-decoration: none;
        font-size: 25px;
        margin: 0px auto 35px;
        border-radius: 5px;
        cursor: pointer;
        border: none;
      }
      .gumbr {
        background-color: #d8392e;
        display: block;
        width: 200px;
        color: white;
        padding: 13px 30px;
        text-decoration: none;
        font-size: 25px;
        margin: 0px auto 35px;
        border-radius: 5px;
        cursor: pointer;
        border: none;
      }
    </style>
    <meta name="viewport" content="width=device-width, initial-scale=1.0" />
    <title>Esp32</title>
  </head>
  <body>
    <h1>Esp32 spletni strežnik</h1>
    <a class="gumb" href="/1">Modra ON</a>
    <a class="gumb" href="/0">Modra OFF</a>
    <a class="gumbr" href="/3">Rdeča ON</a>
    <a class="gumbr" href="/2">Rdeča OFF</a>
    <a class="gumbz" href="/5">Zelena ON</a>
    <a class="gumbz" href="/4">Zelena OFF</a>
    <p>HTTP strežnik je zagnan.</p>
  </body>
</html>
)rawliteral";

const char HTML3[] PROGMEM = R"rawliteral(
<!doctype html>
<html lang="sl">
  <head>
    <meta charset="UTF-8" />
    <style>
      html {
        font-family: Arial, Helvetica;
        text-align: center;
      }
      body {
        margin-top: 50px;
      }
      h1 {
        color: #444444;
        margin: 50px auto 30px;
      }
      h3 {
        color: #444444;
        margin-bottom: 50px;
      }
      .gumb {
        background-color: #3498db;
        display: block;
        width: 200px;
        color: white;
        padding: 13px 30px;
        text-decoration: none;
        font-size: 25px;
        margin: 0px auto 35px;
        border-radius: 5px;
        cursor: pointer;
        border: none;
      }
        .gumbz {
        background-color: #2dcf73;
        display: block;
        width: 200px;
        color: white;
        padding: 13px 30px;
        text-decoration: none;
        font-size: 25px;
        margin: 0px auto 35px;
        border-radius: 5px;
        cursor: pointer;
        border: none;
      }
      .gumbr {
        background-color: #d8392e;
        display: block;
        width: 200px;
        color: white;
        padding: 13px 30px;
        text-decoration: none;
        font-size: 25px;
        margin: 0px auto 35px;
        border-radius: 5px;
        cursor: pointer;
        border: none;
      }
    </style>
    <meta name="viewport" content="width=device-width, initial-scale=1.0" />
    <title>Esp32</title>
  </head>
  <body>
    <h1>Esp32 spletni strežnik</h1>
    <a class="gumb" href="/1">Modra ON</a>
    <a class="gumb" href="/0">Modra OFF</a>
    <a class="gumbr" href="/3">Rdeča ON</a>
    <a class="gumbr" href="/2">Rdeča OFF</a>
    <a class="gumbz" href="/5">Zelena ON</a>
    <a class="gumbz" href="/4">Zelena OFF</a>
    <p>HTTP strežnik je zagnan.</p>
  </body>
</html>
)rawliteral";

const char HTML2[] PROGMEM = R"rawliteral(
<!doctype html>
<html lang="sl">
  <head>
    <meta charset="UTF-8" />
    <style>
      html {
        font-family: Arial, Helvetica;
        text-align: center;
      }
      body {
        margin-top: 50px;
      }
      h1 {
        color: #444444;
        margin: 50px auto 30px;
      }
      h3 {
        color: #444444;
        margin-bottom: 50px;
      }
      .gumb {
        background-color: #3498db;
        display: block;
        width: 200px;
        color: white;
        padding: 13px 30px;
        text-decoration: none;
        font-size: 25px;
        margin: 0px auto 35px;
        border-radius: 5px;
        cursor: pointer;
        border: none;
      }
        .gumbz {
        background-color: #2dcf73;
        display: block;
        width: 200px;
        color: white;
        padding: 13px 30px;
        text-decoration: none;
        font-size: 25px;
        margin: 0px auto 35px;
        border-radius: 5px;
        cursor: pointer;
        border: none;
      }
      .gumbr {
        background-color: #d8392e;
        display: block;
        width: 200px;
        color: white;
        padding: 13px 30px;
        text-decoration: none;
        font-size: 25px;
        margin: 0px auto 35px;
        border-radius: 5px;
        cursor: pointer;
        border: none;
      }
    </style>
    <meta name="viewport" content="width=device-width, initial-scale=1.0" />
    <title>Esp32</title>
  </head>
  <body>
    <h1>Esp32 spletni strežnik</h1>
    <a class="gumb" href="/1">Modra ON</a>
    <a class="gumb" href="/0">Modra OFF</a>
    <a class="gumbr" href="/3">Rdeča ON</a>
    <a class="gumbr" href="/2">Rdeča OFF</a>
    <a class="gumbz" href="/5">Zelena ON</a>
    <a class="gumbz" href="/4">Zelena OFF</a>
    <p>HTTP strežnik je zagnan.</p>
  </body>
</html>
)rawliteral";

const char HTML5[] PROGMEM = R"rawliteral(
<!doctype html>
<html lang="sl">
  <head>
    <meta charset="UTF-8" />
    <style>
      html {
        font-family: Arial, Helvetica;
        text-align: center;
      }
      body {
        margin-top: 50px;
      }
      h1 {
        color: #444444;
        margin: 50px auto 30px;
      }
      h3 {
        color: #444444;
        margin-bottom: 50px;
      }
      .gumb {
        background-color: #3498db;
        display: block;
        width: 200px;
        color: white;
        padding: 13px 30px;
        text-decoration: none;
        font-size: 25px;
        margin: 0px auto 35px;
        border-radius: 5px;
        cursor: pointer;
        border: none;
      }
        .gumbz {
        background-color: #2dcf73;
        display: block;
        width: 200px;
        color: white;
        padding: 13px 30px;
        text-decoration: none;
        font-size: 25px;
        margin: 0px auto 35px;
        border-radius: 5px;
        cursor: pointer;
        border: none;
      }
      .gumbr {
        background-color: #d8392e;
        display: block;
        width: 200px;
        color: white;
        padding: 13px 30px;
        text-decoration: none;
        font-size: 25px;
        margin: 0px auto 35px;
        border-radius: 5px;
        cursor: pointer;
        border: none;
      }
    </style>
    <meta name="viewport" content="width=device-width, initial-scale=1.0" />
    <title>Esp32</title>
  </head>
  <body>
    <h1>Esp32 spletni strežnik</h1>
    <a class="gumb" href="/1">Modra ON</a>
    <a class="gumb" href="/0">Modra OFF</a>
    <a class="gumbr" href="/3">Rdeča ON</a>
    <a class="gumbr" href="/2">Rdeča OFF</a>
    <a class="gumbz" href="/5">Zelena ON</a>
    <a class="gumbz" href="/4">Zelena OFF</a>
    <p>HTTP strežnik je zagnan.</p>
  </body>
</html>
)rawliteral";

const char HTML4[] PROGMEM = R"rawliteral(
<!doctype html>
<html lang="sl">
  <head>
    <meta charset="UTF-8" />
    <style>
      html {
        font-family: Arial, Helvetica;
        text-align: center;
      }
      body {
        margin-top: 50px;
      }
      h1 {
        color: #444444;
        margin: 50px auto 30px;
      }
      h3 {
        color: #444444;
        margin-bottom: 50px;
      }
      .gumb {
        background-color: #3498db;
        display: block;
        width: 200px;
        color: white;
        padding: 13px 30px;
        text-decoration: none;
        font-size: 25px;
        margin: 0px auto 35px;
        border-radius: 5px;
        cursor: pointer;
        border: none;
      }
        .gumbz {
        background-color: #2dcf73;
        display: block;
        width: 200px;
        color: white;
        padding: 13px 30px;
        text-decoration: none;
        font-size: 25px;
        margin: 0px auto 35px;
        border-radius: 5px;
        cursor: pointer;
        border: none;
      }
      .gumbr {
        background-color: #d8392e;
        display: block;
        width: 200px;
        color: white;
        padding: 13px 30px;
        text-decoration: none;
        font-size: 25px;
        margin: 0px auto 35px;
        border-radius: 5px;
        cursor: pointer;
        border: none;
      }
    </style>
    <meta name="viewport" content="width=device-width, initial-scale=1.0" />
    <title>Esp32</title>
  </head>
  <body>
    <h1>Esp32 spletni strežnik</h1>
    <a class="gumb" href="/1">Modra ON</a>
    <a class="gumb" href="/0">Modra OFF</a>
    <a class="gumbr" href="/3">Rdeča ON</a>
    <a class="gumbr" href="/2">Rdeča OFF</a>
    <a class="gumbz" href="/5">Zelena ON</a>
    <a class="gumbz" href="/4">Zelena OFF</a>
    <p>HTTP strežnik je zagnan.</p>
  </body>
</html>
)rawliteral";

// tu določimo, kaj se zgodi, če uporabnik vpiše korenski ("root") naslov našega strežnika
// na esp32 moduli (npr. http//192.168.1.78/) - request "/" pomeni korenski naslov
void handle_root() {
  server.send(200, "text/html; charset=UTF-8", HTML); // pošljemo HTTP odgovor s statusno kodo 200 (OK), vsebino tipa "text/html" in spletno stranjo
  // strežnik klientu (Chrome, firefox...) pošlje kot odziv, t.j. response string "Pozdravljen svet...",
  // koda 200 predstavlja standardni odzov na uspešno HTTP zahtevo ("request")
}

void handle_1() {
  LED1status = HIGH; //spremenjivki dodelimo status high, kar pomeni, da je LED prižgana, v zanki loop ves čas preverjamo vrednost te spremenjivke in glede na to prižigamo/ugašamo led diodo
  server.send(200, "text/html; charset=UTF-8", HTML1); // pošljemo HTTP odgovor s statusno kodo 200 (OK), vsebino tipa "text/html" in besedilom v spremenljivki HTML1
}

void handle_0() {
  LED1status = LOW; //spremenjivki dodelimo status low, kar pomeni, da je LED ugasnjena, v zanki loop ves čas preverjamo vrednost te spremenjivke in glede na to prižigamo/ugašamo led diodo
  server.send(200, "text/html; charset=UTF-8", HTML0); // pošljemo HTTP odgovor s statusno kodo 200 (OK), vsebino tipa "text/html" in besedilom v spremenljivki HTML1
}

void handle_3() {
  LED2status = HIGH; //spremenjivki dodelimo status low, kar pomeni, da je LED ugasnjena, v zanki loop ves čas preverjamo vrednost te spremenjivke in glede na to prižigamo/ugašamo led diodo
  server.send(200, "text/html; charset=UTF-8", HTML3); // pošljemo HTTP odgovor s statusno kodo 200 (OK), vsebino tipa "text/html" in besedilom v spremenljivki HTML1
}
void handle_2() {
  LED2status = LOW; //spremenjivki dodelimo status low, kar pomeni, da je LED ugasnjena, v zanki loop ves čas preverjamo vrednost te spremenjivke in glede na to prižigamo/ugašamo led diodo
  server.send(200, "text/html; charset=UTF-8", HTML2); // pošljemo HTTP odgovor s statusno kodo 200 (OK), vsebino tipa "text/html" in besedilom v spremenljivki HTML1
}
void handle_5() {
  LED3status = HIGH; //spremenjivki dodelimo status low, kar pomeni, da je LED ugasnjena, v zanki loop ves čas preverjamo vrednost te spremenjivke in glede na to prižigamo/ugašamo led diodo
  server.send(200, "text/html; charset=UTF-8", HTML5); // pošljemo HTTP odgovor s statusno kodo 200 (OK), vsebino tipa "text/html" in besedilom v spremenljivki HTML1
}
void handle_4() {
  LED3status = LOW; //spremenjivki dodelimo status low, kar pomeni, da je LED ugasnjena, v zanki loop ves čas preverjamo vrednost te spremenjivke in glede na to prižigamo/ugašamo led diodo
  server.send(200, "text/html; charset=UTF-8", HTML4); // pošljemo HTTP odgovor s statusno kodo 200 (OK), vsebino tipa "text/html" in besedilom v spremenljivki HTML1
}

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
  
  //NOVO
  server.on("/1", handle_1); // ko vpišemo IP naslov, na koncu "/1" v brskalnik in pritisnemo Enter, tedaj
  // strežnik na esp32 modulu dobi zahtevo "request" "/1" in izvede se funkcija handle_1(), ki smo jo definirali zgoraj
  server.on("/0", handle_0); // ko vpišemo IP naslov, na koncu "/0" v brskalnik in pritisnemo Enter, tedaj
  // strežnik na esp32 modulu dobi zahtevo "request" "/0" in izvede se funkcija handle_0(), ki smo jo definirali zgoraj
  server.on("/3", handle_3);
  server.on("/2", handle_2);
  server.on("/5", handle_5);
  server.on("/4", handle_4);
  server.begin(); // zaženemo strežnik na modulu, ki posluža na portu 80 in čaka na zahteve ("request") od klientov
  // npr. brskalnika Chrome

  // ta del kode uporabimo kot indikator, da se je program prenesel na ESP32 modul, modra LED dioda bo dvakrat utripnila
  pinMode(2, OUTPUT); // pin (nožica) št. 2 bo uporabljen kot digitalni izhod (na nožici 2 je povezana vgrajena LD dioda na esp32)
  pinMode(5, OUTPUT);
  pinMode(18, OUTPUT);
  
  digitalWrite(2, HIGH); // na pin 2 zapišemo visoko vrednost (LED dioda se prižge)
  delay(250); // počakamo 250ms
  digitalWrite(2, LOW); // na pin 2 zapišemo nizko vrednost (LED dioda se ugasne)
  digitalWrite(5, HIGH);
  delay(250);
  digitalWrite(5, LOW);
  digitalWrite(18, HIGH);
  delay(250);
  digitalWrite(18, LOW);
}

void loop() {
  // put your main code here, to run repeatedly:
  // tu zapišemo kodo, ki se ponavljajoče izvaja, dokler je esp32 vklopljen
  server.handleClient(); // preverimo, če je prišla kakšna zahteva ("request") od klienta (npr. brsklanika) in če je,
  // tedaj jo obdelamo in pošljemo ustrezen odgovor ("response")
  if(LED1status == HIGH)
  {
    digitalWrite(LED1pin, HIGH);
  } else{
    digitalWrite(LED1pin, LOW);
  }
  if(LED2status == HIGH)
  {
    digitalWrite(LED2pin, HIGH);
  } else{
    digitalWrite(LED2pin, LOW);
  }
    if(LED3status == HIGH)
  {
    digitalWrite(LED3pin, HIGH);
  } else{
    digitalWrite(LED3pin, LOW);
  }

}