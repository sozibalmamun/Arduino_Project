void manual(void) {

  if (strcmp(command, "") == 0) {// its manual event
    if (!digitalRead(DetectRelay)) {// moto on

      if (!sentData.manualState) {
        pumpStartTime = millis() / 1000;
        motorNextOnTimeValue = MOTOR_OFF_RESET_TIME;

        Serial.println("moto on manually");
      }
      sentData.manualState = true;
      sentData.manualStart = "On";

    } else {// moto off section

      if (sentData.manualState) {
        Serial.println("moto off manually");

        nextOnInterval = millis() / 1000;
        sentData.pumpState = false;
        sentData.pumpRunningTimeInterval = 0;  // reset timer
        pumpStartTime = 0;
      }
      sentData.manualState = false;
      sentData.manualStart = "Off";
    }
  } 
  ///// 
  else if (strcmp(command, "On") == 0) { //its apps event

    if (digitalRead(DetectRelay)) {
      command = "";
      sentData.manualState = true;// go to  @moto off section
    }

  }
  /////
}
