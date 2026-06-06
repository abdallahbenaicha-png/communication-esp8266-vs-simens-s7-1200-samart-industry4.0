#include <ESP8266WiFi.h>
#include <ModbusIP_ESP8266.h>
#include <DHT.h>

// ================= DHT11 =================
#define DHTPIN D2
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

// ================= WIFI =================
const char* ssid = "Orange-5E5A";
const char* password = "T319JMD9A80";

// ================= IP FIXE =================
IPAddress local_IP(192, 168, 1, 20);
IPAddress gateway(192, 168, 1, 1);
IPAddress subnet(255, 255, 255, 0);

// ================= MODBUS =================
ModbusIP mb;

// ================= REGISTERS =================
const int TEMP_REG = 0;
const int HUM_REG  = 1;

void setup() {

  // ===== INITIALISATION SERIAL =====
  Serial.begin(115200);

  // ===== INITIALISATION DHT11 =====
  dht.begin();

  // ===== CONFIGURATION IP FIXE =====
  if (!WiFi.config(local_IP, gateway, subnet)) {
    Serial.println("Erreur configuration IP");
  }

  // ===== CONNEXION WIFI =====
  WiFi.begin(ssid, password);

  Serial.print("Connexion WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi connecté");

  // ===== AFFICHAGE IP =====
  Serial.print("Adresse IP ESP8266 : ");
  Serial.println(WiFi.localIP());

  // ===== DEMARRAGE MODBUS TCP SERVER =====
  mb.server();

  // ===== CREATION HOLDING REGISTERS =====
  mb.addHreg(TEMP_REG);
  mb.addHreg(HUM_REG);

  Serial.println("Modbus TCP Server démarré");
}

void loop() {

  // ===== GESTION MODBUS =====
  mb.task();

  // ===== LECTURE CAPTEUR DHT11 =====
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  // ===== VERIFICATION LECTURE =====
  if (!isnan(temperature) && !isnan(humidity)) {

    // ===== ECRITURE DANS REGISTRES MODBUS =====
    mb.Hreg(TEMP_REG, (int)temperature);
    mb.Hreg(HUM_REG, (int)humidity);

    // ===== AFFICHAGE MONITORING =====
    Serial.print("Temperature : ");
    Serial.print(temperature);
    Serial.println(" °C");

    Serial.print("Humidite : ");
    Serial.print(humidity);
    Serial.println(" %");

    Serial.println("----------------------------");

  } 
  else {

    Serial.println("Erreur lecture DHT11");
  }

  // ===== TEMPS D'ATTENTE =====
  delay(2000);
}
