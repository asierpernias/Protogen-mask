#include <WiFi.h>
#include <esp_now.h>

const int fingers[8] = {32, 25, 26, 27, 18, 19, 21, 22};
const int NUM_FINGERS = sizeof(fingers) / sizeof(fingers[0]);

struct Finger {
  bool touching;
  bool was_touching;
  uint32_t last_change; // time since last change
  uint32_t contact_start; // when the touch started
  bool pending_short;
  uint32_t release_time;
  bool second_touch;
};

Finger state[NUM_FINGERS];

const uint32_t antirebote = 40;
const uint32_t long_touch = 500;
const uint32_t double_touch_window = 300; //window since the first touch ended


struct __attribute__((packed)) Packet {
  uint8_t finger; // 1 a 8 dedo que se ha tocado
  uint8_t type; // Tipo de toque 1 = corto 2 = largo
  uint8_t battery; // 0 a 100% representa la bateria restante de la placa emisora. Se manejara mas tarde en la placa central
};

uint8_t broadcastAddr[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF}; // abre la señal a qualquier MAC que este escuchando, limita el cifrado y la confirmacion de llegada

uint8_t readBattery(){
  float v = 2.0 * analogReadMilliVolts(34) / 1000.0;
  return constrain((v - 3.3) / (4.2 - 3.3) * 100, 0, 100);
}

void sendEvent(int i, uint8_t type){
  Packet p;
  p.finger = i+1;
  p.type = type;
  p.battery = readBattery();
  esp_now_send(broadcastAddr, (uint8_t *)&p, sizeof(p));
}

void setup() {
  Serial.begin(115200);
  for (int i = 0; i < NUM_FINGERS; i++){
    pinMode(fingers[i], INPUT_PULLUP);
  }

  WiFi.mode(WIFI_STA);
  if (esp_now_init() != ESP_OK){
    Serial.println("Error starting ESP-NOW");
    return;
  }

  esp_now_peer_info_t peer = {};
  memcpy(peer.peer_addr, broadcastAddr, 6);
  peer.channel = 0;
  peer.encrypt = false;
  esp_now_add_peer(&peer);
}

void loop() {
  uint32_t now = millis();

  static uint32_t lastBat = 0;
  if (now - lastBat >= 10000){
    lastBat = now;
    sendEvent(-1, 0); // dedo -1 y tipo 0  por lo que envio unicamente la batreia
  }

  for (int i = 0; i < NUM_FINGERS; i++){
    bool reading = (digitalRead(fingers[i]) == LOW);

    if (reading != state[i].touching && now - state[i].last_change >= antirebote){
      state[i].was_touching = state[i].touching;
      state[i].touching = reading;
      state[i].last_change = now;

      if (state[i].touching){
        state[i].contact_start = now;

        state[i].second_touch = state[i].pending_short && now - state[i].release_time <= double_touch_window; 
        state[i].pending_short = false;
        Serial.print("Dedo ");
        Serial.print(i + 1);
        Serial.println(" toca");
      } else {
        uint32_t duration = now - state[i].contact_start;
        Serial.print("Dedo ");
        Serial.print(i +1);
        Serial.print(" durante ");
        Serial.print(duration);
        Serial.println(duration >= long_touch ? " ms (Largo)" : " ms (CORTO)");

        if (duration >= long_touch) {
          sendEvent(i, 2);
        } else if (state[i].second_touch) {
          sendEvent(i, 3);
        } else {
          state[i].pending_short = true;
          state[i].release_time = now;
        }
        state[i].second_touch = false;
      }
    }
    if (state[i].pending_short && now -state[i].release_time > double_touch_window){ // causante del delay de el typo 1 de toque. El delagy es igual a la ventana del doble toque (300ms rn)
        state[i].pending_short = false;
        sendEvent(i, 1);
    }
  }
}
