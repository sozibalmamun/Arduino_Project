
#include <SPI.h>
#include <LoRa.h>
#include <ArduinoJson.h>

SPIClass SPI_2(2);

#define SS PA15
#define RST PA0
#define DI0 PA1

#define OnRelay PA7
#define OffRelay PA6
#define DetectRelay PC14
#define OnLED PA2
#define OffLED PA5
#define ForbidLED PB11

#define MOTOR_ON_TIME 1000000   // AS needed
#define MOTOR_OFF_TIME 1000000  // AS needed
#define SEND_INTERVAL  5000


typedef struct {
  bool pumpState;
  uint32_t pumpRunningTimeInterval;
  uint32_t pumpResetTimeInterval;
  String manualStart;
  bool manualState;
} payload;
payload sentData;

uint32_t pumpStartTime = 0;
uint32_t nextOnInterval = 0;
uint32_t received_Timer = 0;
unsigned long lastSendTime = 0;

bool command = 0;

//volatile uint32_t seconds = 0;
//volatile uint32_t minutes = 0;
//volatile uint32_t hours = 0;


void loop() {
  unsigned long currentTime = millis();
  if (currentTime - lastSendTime > SEND_INTERVAL) {
    lastSendTime = currentTime;
    sendData();
    //    Serial.print("command: ");
    //    Serial.println(command);
    //    Serial.print("State: ");
    //    Serial.println(isRelayOn);
    //    Serial.print("relay pin: ");
    //    Serial.println(digitalRead(DetectRelay));
  } else {

    receiveData();
    Manual();

    if ((millis() / 1000) > received_Timer + MOTOR_ON_TIME && received_Timer > 0) {  // pump off after MOTOR_ON_TIME
      pumpOff();
    }
    if (pumpStartTime != 0) {                                              // incriment pump time
      sentData.pumpRunningTimeInterval = millis() / 1000 - pumpStartTime;  // start timer
    }
    if (nextOnInterval != 0) {
      sentData.pumpResetTimeInterval = millis() / 1000 - nextOnInterval;  // start timer
      if (sentData.pumpRunningTimeInterval >= MOTOR_OFF_TIME) {
        nextOnInterval = 0;
        sentData.pumpResetTimeInterval = 0;
      }
    }
  }
}
