// Importar Librerías 
#include <WiFi.h>
#include "FirebaseESP32.h" 
#include <time.h>

// Definición de Pines 
#define PIN_BOTON 15

// Llaves secretas
#define API_KEY "AIzaSyD6QXp6oXq-G9cpXtJoC1Fj_V9ioeO_w24"
#define USER_ID "nF6RXdIPjzL5RyGxoXM45OrpLrj2"
#define DATABASE_URL "https://certamen3-iot-default-rtdb.firebaseio.com"

// --- Objetos de Firebase ---
FirebaseConfig fbConfig;
FirebaseAuth fbAuth;
FirebaseData fbData;
FirebaseData fbStream;

// --- Variables Globales ---
int conteo = 0;
bool botonPresionado = false;
String rutaConteo = "/usuarios/" + String(USER_ID) + "/datos/conteo_actual";
String rutaComandoReset = "/usuarios/" + String(USER_ID) + "/comandos";

// --- Parte 3: Configuración Inicial (setup) ---
void setup() {
  Serial.begin(115200);
  pinMode(PIN_BOTON, INPUT_PULLUP);

  // Conexión WiFi de Wokwi
  WiFi.begin("Wokwi-GUEST", "", 6);
  while (WiFi.status() != WL_CONNECTED) { delay(100); }

  Serial.println("Configurando la hora desde el servidor NTP...");
  configTime(0, 0, "pool.ntp.org"); // Configura el servidor de tiempo
  
  time_t now = time(nullptr);
  while (now < 8 * 3600 * 2) { // Espera a que la hora sea válida 
      delay(500);
      now = time(nullptr);
  }
  Serial.println("Hora configurada correctamente!");

  // Conexión a Firebase
  fbConfig.api_key = API_KEY;
  fbConfig.database_url = DATABASE_URL;
  fbConfig.signer.test_mode = true; 
  fbAuth.user.email = String(USER_ID) + "@test.com";
  fbAuth.user.password = "123456";
  Firebase.begin(&fbConfig, &fbAuth);
  Firebase.reconnectWiFi(true);

  // Suscripción al Stream (Escuchar Comandos)
// Suscripción al Stream (Escuchar Comandos)
Serial.println("Intentando conectarse al Stream (para escuchar)...");
if (!Firebase.beginStream(fbStream, rutaComandoReset)) {
  Serial.println("¡FALLO! Error al iniciar el Stream!");
  Serial.println("¡DETEN (■), REFRESCA (F5) Y REINTENTA!");
  Serial.println("-----------------------------------");
} else {
  Serial.println("-----------------------------------");
  Serial.println("¡ÉXITO! Conectado y escuchando.");
  Serial.println("¡AHORA SÍ, PUEDES EJECUTAR FLUTTER!");
  Serial.println("-----------------------------------");
}
}
// --- Parte 4: Bucle Principal (loop) ---
void loop() {

  // Tarea 1: Revisar el botón (Escribir en Firebase)
  if (digitalRead(PIN_BOTON) == LOW && !botonPresionado) {
    botonPresionado = true; 
    conteo++;
    Serial.println("Nuevo conteo: " + String(conteo));
    Firebase.setInt(fbData, rutaConteo, conteo);
  }
  if (digitalRead(PIN_BOTON) == HIGH) {
    botonPresionado = false;
  }

  // Tarea 2: Revisar comandos de la App (Leer de Firebase)
  if (fbStream.streamAvailable()) {
    if (Firebase.readStream(fbStream)) {
      if (fbStream.dataPath() == "/reset" && fbStream.boolData() == true) {
        Serial.println("¡Comando de RESET recibido!");
        conteo = 0; 
        Firebase.setInt(fbData, rutaConteo, 0); // Escribe el 0
        Firebase.setBool(fbData, rutaComandoReset + "/reset", false); // Limpia el comando
      }
    }
  }
  delay(20); 
}