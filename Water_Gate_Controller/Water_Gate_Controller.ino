#include <ArduinoJson.h>
#include <LoRa.h>
StaticJsonDocument<200> jsonDoc;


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

// #define PIR
//#define DEBUG

#if defined(PIR)
volatile unsigned long pirResetInterval = 0;
volatile bool motionDetected = false;
#define PIR_RESET_INTERVAL 5000
#define Pir1 PB4
#define Pir2 PB3
#endif

#define SS PA4   // LoRa NSS (Chip Select)
#define RST PB0  // LoRa Reset
#define DI0 PB1  // LoRa IRQ (Interrupt)
#define OPENING_TIME 12000
#define LDR_THRESHOLD 500
#define SEND_INTERVAL 5000
volatile unsigned long lastSendTime = 0;

struct GateControl {
  int pinA;
  int pinB;
  bool isActive;
  bool isRuning;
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

#if defined(PIR)
  pinMode(Buzzer, OUTPUT);
#endif
  pinMode(LED, OUTPUT);

  pinMode(LDR, INPUT_ANALOG);
  pinMode(Battery, INPUT_ANALOG);



  pinMode(SS, OUTPUT);
  pinMode(DI0, INPUT);

#if defined(PIR)
  pinMode(Pir1, INPUT_PULLUP);  // or INPUT_PULLDOWN if needed
  pinMode(Pir2, INPUT_PULLUP);
#endif

  LoRa.setPins(SS, RST, DI0);

  Serial.print("Starting LoRa!");
  if(!LoRa.begin(433E6)) {
    Serial.println("failed!");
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

  unsigned long currentTime = millis();
  if (currentTime - lastSendTime > SEND_INTERVAL) {
    lastSendTime = currentTime;
    sendData();
  }

  receiveData();
  updateGate(gate1);
  updateGate(gate2);
  updateGate(gate3);
  updateGate(gate4);

#if defined(PIR)
  if (millis() > pirResetInterval + PIR_RESET_INTERVAL) {
  }
#endif
  externalEvent(
#if defined(PIR)
    digitalRead(Pir1) || digitalRead(Pir2)
#else
    false
#endif
  );
}
