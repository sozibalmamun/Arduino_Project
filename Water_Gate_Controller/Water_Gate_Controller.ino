// #include <Arduino_JSON.h>
// #include <SPI.h>
#include <LoRa.h>

#define G1A PB11
#define G1B PB10
#define G2A PB9
#define G2B PB8
#define G3A PB15
#define G3B PB14
#define G4A PB13
#define G4B PB12

#define LDR PA1
#define Battery PA0
#define Buzzer PB15
#define LED PB7

#define Pir1 PB4
#define Pir2 PB3

#define SS PA4   // LoRa NSS (Chip Select)
#define RST PB0  // LoRa Reset
#define DI0 PB1  // LoRa IRQ (Interrupt)
#define OPENING_TIME 12000





// String DeviceId = "";
// bool Gate1 = 0;
// bool Gate2 = 0;
// bool Gate3 = 0;
// bool Gate4 = 0;

// float Bat = 0;
// int Light = 0;

struct GateControl {
  int pinA;
  int pinB;
  bool isActive;  // true = opening, false = closing
  unsigned long startTime;
};
GateControl gate1 = { G1A, G1B, false, false, 0 };
GateControl gate2 = { G2A, G2B, false, false, 0 };
GateControl gate3 = { G3A, G3B, false, false, 0 };
GateControl gate4 = { G4A, G4B, false, false, 0 };

enum CommandType {
  CMD_NONE,
  CMD_OPEN1,
  CMD_CLOSE1,
  CMD_OPEN2,
  CMD_CLOSE2,
  CMD_OPEN3,
  CMD_CLOSE3,
  CMD_OPEN4,
  CMD_CLOSE4
};


void setup() {
  Serial.begin(115200);
  pinMode(G1A, OUTPUT);
  pinMode(G1B, OUTPUT);
  pinMode(G2A, OUTPUT);
  pinMode(G2B, OUTPUT);
  pinMode(G3A, OUTPUT);
  pinMode(G3B, OUTPUT);
  pinMode(G4A, OUTPUT);
  pinMode(G4B, OUTPUT);

  pinMode(Buzzer, OUTPUT);
  pinMode(LED, OUTPUT);

  pinMode(SS, OUTPUT);
  pinMode(DI0, INPUT);
  pinMode(Pir1, INPUT);
  pinMode(Pir1, INPUT);

  LoRa.setPins(SS, RST, DI0);

  if (!LoRa.begin(433E6)) {
    // Serial.println("Starting LoRa failed!");
    // while (1)
    //   ;
  }

  // **Must Match with Receiver**
  LoRa.setSyncWord(0xA5);
  LoRa.setSpreadingFactor(7);      // **Matching SF**
  LoRa.setSignalBandwidth(250E3);  // **Matching BW**
  LoRa.setCodingRate4(5);          // **Matching CR**
  LoRa.enableCrc();                // **Enable CRC**
}



void loop() {

  receiveData();
  if (gate1.isActive || gate2.isActive || gate3.isActive || gate4.isActive) {
    updateGate(gate1);
    updateGate(gate2);
    updateGate(gate3);
    updateGate(gate4);
  }

  
}
