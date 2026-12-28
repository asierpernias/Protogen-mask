// Basic code for the esp32 that will be the reciever of the signals sent by the glove
// (Do not take this note into account while reviewing) IF YOU ARE LOOKING FOR THE ACTUAL LED MATRIX CONTROLLER CODE IT IS STORAGED <set the file path later>

#include <WiFi.h>
#include <esp_now.h>

struct __attribute__((packed)) Packet {
    uint8_t finger; // Dedo exacto del 1 al 8
    uint8_t type; // 1 corto 2 largo 3 doble
    uint8_t battery; // bateria 
};

// Logica para la recepcion de datos
void onRecieve(const esp_now_recv_info_t *info, const uint8_t *data, int len){
    if (len != sizeof(Packet)) return; // Fallar en la recepcion si el paquete recibido no yiene la misma longitud

    Packet p;
    memcpy(&p, data, sizeof(p));
    if (p.finger == 0){
        Serial.printf("Bateria: %d%%\n", p.battery);
        return;  
    };
    if (p.finger < 1 || p.finger > 8) return;
    const char* nombre = p.type == 3 ? "DOBLE" : (p.type == 2 ? "LARGO" : "CORTO");
    Serial.printf("Dedo %d: %s \n Bateria: %d%%", p.finger, nombre, p.battery);

    // Aqui iria la logica de como responde la placa central a los toques. En mi caso cambiara las animaciones.
  
};

void setup(){
    Serial.begin(115200);
    WiFi.mode(WIFI_STA);

    if (esp_now_init() != ESP_OK){
        Serial.println("Failed starting ESP-NOW");
        return;
    }
    esp_now_register_recv_cb(onRecieve);
}

void loop(){}