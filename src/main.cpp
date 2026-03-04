#include <Arduino.h>
#include "WiFi.h"

void setup() {
    // Matches the monitor_speed in platformio.ini
    Serial.begin(115200); 

    // Set WiFi to station mode and disconnect from any previous AP
    WiFi.mode(WIFI_STA);
    WiFi.disconnect();
    delay(100);

    Serial.println("Setup done. Hardware initialized.");
}

void loop() {
    Serial.println("Starting network scan...");

    // scanNetworks returns the number of networks found
    int n = WiFi.scanNetworks();
    Serial.println("Scan complete.");

    if (n == 0) {
        Serial.println("No networks found. Check power/antenna.");
    } else {
        Serial.print(n);
        Serial.println(" networks found:");
        for (int i = 0; i < n; ++i) {
            // Print SSID and RSSI (Signal Strength) for each network found
            Serial.printf("%d: %s (%d dBm)\n", i + 1, WiFi.SSID(i).c_str(), WiFi.RSSI(i));
            delay(10);
        }
    }
    Serial.println("-----------------------");
    
    // Wait 5 seconds before scanning again
    delay(5000); 
}
