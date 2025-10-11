#include "MPU6500.h"
#include "TOF.h"
#include "Magnet_Driver.h"
#include <Arduino.h>
#include <Wire.h>
#include <math.h>
#include <WiFi.h>
#include <WiFiClient.h>
#include <WebServer.h>
#include <Update.h>
#include "Webpages.h"
#include "Global.h"



#define PIN_Servo_PWM 1
#define LDR1 19
#define LDR2 5
#define SDA 41
#define SCL 42

const char *host = "esp32";
const char *ssid = "cui028";
const char *password = "cui028wifi";

WebServer server(80);

/* ---------- Pins (GPIO numbers) ---------- */


  void setup() {
   

    Serial.begin(115200);    
    // Server Setup
    Serial.println("");
    Serial.print("AP set to ");
    Serial.println(ssid);
    Serial.print("IP address: ");
    Serial.println(WiFi.softAPIP());
    // Connect to WiFi network
    WiFi.begin(ssid, password);
    Serial.println("");
    // Wait for connection
    while (WiFi.status() != WL_CONNECTED)
    {
        delay(500);
         Serial.print(".");
    }
    Serial.println("");
    Serial.print("Connected to ");
    Serial.println(ssid);
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
    ServerSetup();
    delay(1);
    server.begin();

    Wire.begin(SDA, SCL, 100000);
    mpuInit();
    IMU_Calibrate();

    // vl53Init();


  }
  void loop() {
  float LDR1V = analogRead(LDR1) * (3.3/4095);
  float LDR2V = analogRead(LDR2) * (3.3/4095);
  Serial.printf("Photoresistor 1 Voltage V=%.2f\n", LDR1V);
  Serial.printf("Photoresistor 2 Voltage V=%.2f\n", LDR2V);
  // vl53ReadDistance();
  
  server.handleClient();
  
  readAndPrintIMU();
    delay(1000);
}

