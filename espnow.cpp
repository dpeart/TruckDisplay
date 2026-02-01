#include <WiFi.h>
#include <esp_now.h>
#include "esp_wifi.h"
#include "data.h"
#include "espnow.h"
#include <TruckCommon.h>
#include <debug.h>

// --- Double-buffering: use the global gauge_raw buffer ---
// Declare as extern since it's defined in TruckCommon.cpp
extern volatile GaugePacket gauge_raw;

// Callback for ESP-NOW receive
void onEspNowRecv(const esp_now_recv_info_t *info, const uint8_t *data, int len) {
    Serial.println("CALLBACK FIRED");
    if (len != sizeof(GaugePacket)) {
        Serial.print("Bad packet size: ");
        Serial.println(len);
        return;
    }
    // --- Updated: Write received data to gauge_raw only ---
    memcpy((void*)&gauge_raw, data, sizeof(GaugePacket));

    // Optionally, you can set a flag if you want to trigger a UI update elsewhere
    // (not strictly needed for double-buffering, but left for your logic)
    // newData = true;
    // packetCount++; // If you want to keep stats, you can still increment here

    Serial.print("Packets received: ");
    Serial.println(++packetCount);
    Serial.print("RX from ");
    for (int i = 0; i < 6; i++) {
        Serial.printf("%02X", info->src_addr[i]);
        if (i < 5) Serial.print(":");
    }
    Serial.println();
    // Print the just-received packet for debugging
    printGaugePacket((GaugePacket&)gauge_raw);
}

// The rest of your ESP-NOW setup and process functions remain unchanged
void init_espnow() {
    Serial.begin(115200);
    delay(300);
    WiFi.mode(WIFI_STA);
    WiFi.disconnect();
    esp_wifi_set_channel(1, WIFI_SECOND_CHAN_NONE);
    if (esp_now_init() == ESP_OK) {
        Serial.println("ESP-NOW init success");
    } else {
        Serial.println("ESP-NOW init failed");
    }
    esp_now_peer_info_t peer = {};
    memset(&peer, 0, sizeof(peer));
    peer.channel = 1;
    peer.encrypt = false;
    memset(peer.peer_addr, 0xFF, 6);
    if (esp_now_add_peer(&peer) == ESP_OK) {
        Serial.println("Broadcast peer added");
    } else {
        Serial.println("Failed to add broadcast peer");
    }
    esp_now_register_recv_cb(onEspNowRecv);
    Serial.println("ESP-NOW Receiver Ready");
}

void process_espnow() {
    // If you want to process new data, you can use a flag here
    // (not required for double-buffering, but left for your logic)
    // if (newData) {
    //     newData = false;
    //     Serial.println("Packet applied to currentState");
    //     // Optionally trigger UI update here
    // }
}


// #include <WiFi.h>
// #include <esp_now.h>
// #include "esp_wifi.h"
// #include "data.h"
// #include "espnow.h"
// #include <TruckCommon.h>
// #include <debug.h>

// // Callback for ESP-NOW receive
// void onEspNowRecv(const esp_now_recv_info_t *info, const uint8_t *data, int len) {
//     Serial.println("CALLBACK FIRED");
//     if (len != sizeof(GaugePacket)) {
//         Serial.print("Bad packet size: ");
//         Serial.println(len);
//         return;
//     }
//     memcpy(&currentState, data, sizeof(GaugePacket));
//     newData = true;
//     packetCount++;
//     Serial.print("Packets received: ");
//     Serial.println(packetCount);
//     Serial.print("RX from ");
//     for (int i = 0; i < 6; i++) {
//         Serial.printf("%02X", info->src_addr[i]);
//         if (i < 5) Serial.print(":");
//     }
//     Serial.println();
//     printGaugePacket(currentState);
// }

// void init_espnow() {
//     Serial.begin(115200);
//     delay(300);
//     WiFi.mode(WIFI_STA);
//     WiFi.disconnect();
//     esp_wifi_set_channel(1, WIFI_SECOND_CHAN_NONE);

//     if (esp_now_init() == ESP_OK) {
//         Serial.println("ESP-NOW init success");
//     } else {
//         Serial.println("ESP-NOW init failed");
//     }

//     esp_now_peer_info_t peer = {};
//     memset(&peer, 0, sizeof(peer));
//     peer.channel = 1;
//     peer.encrypt = false;
//     memset(peer.peer_addr, 0xFF, 6);

//     if (esp_now_add_peer(&peer) == ESP_OK) {
//         Serial.println("Broadcast peer added");
//     } else {
//         Serial.println("Failed to add broadcast peer");
//     }

//     esp_now_register_recv_cb(onEspNowRecv);
//     Serial.println("ESP-NOW Receiver Ready");
// }

// void process_espnow() {
//     if (newData) {
//         newData = false;
//         Serial.println("Packet applied to currentState");
//         // Optionally trigger UI update here
//     }
// }
