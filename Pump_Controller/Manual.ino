void manual(void) {

  if (!digitalRead(DetectRelay)) {

    sentData.manualStart = "On";
    sentData.manualState = true;
    sentData.pumpState = true;

    if (pumpStartTime == 0) {
      pumpStartTime = millis() / 1000;
    }

  } else {
    // reset all at manual off
    sentData.manualStart = "";
    sentData.manualState = false;
    if (!digitalRead(OnRelay))sentData.pumpState = false;

    sentData.pumpRunningTimeInterval = 0;
    pumpStartTime = 0;

  }
}
