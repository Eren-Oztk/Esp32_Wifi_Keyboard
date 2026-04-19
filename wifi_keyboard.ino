#include <WiFi.h>
#include <ESPAsyncWebServer.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "secrets.h"

// Wi-Fi ayarları — secrets.h dosyasından okunur
const char* ssid     = WIFI_SSID;
const char* password = WIFI_PASSWORD;

// OLED ekran ayarları
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

AsyncWebServer server(80);

void setup() {
  // Seri haberleşmeyi başlat
  Serial.begin(115200);
  
  // OLED ekranı başlat
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3D)) {
    Serial.println(F("OLED başlatılamadı"));
    for(;;);
  }
  display.clearDisplay();
  display.display();
  
  // Wi-Fi'ye bağlan
  WiFi.begin(ssid, password);
  Serial.print("WiFi'ye bağlanılıyor");
  int retryCount = 0;
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
    retryCount++;
    if (retryCount >= 30) {
      Serial.println("\nWiFi bağlantısı başarısız, lütfen ayarları kontrol edin.");
      return;
    }
  }
  Serial.println("\nWiFi bağlantısı başarılı");
  Serial.print("IP Adresi: ");
  Serial.println(WiFi.localIP());

  // Web sunucusu ayarları
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
    request->send(200, "text/html", "<form action='/send' method='POST'><input name='text' type='text'><input type='submit'></form>");
  });

  server.on("/send", HTTP_POST, [](AsyncWebServerRequest *request){
    String text = request->getParam("text", true)->value();
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);
    display.println(text);
    display.display();
    request->send(200, "text/plain", "Mesaj gönderildi: " + text);
  });

  server.begin();
}

void loop() {
  // Boşta döngü
}
