void gsmOn(){
  Serial.println("in gsmOn");
  digitalWrite(GSM_POWER, HIGH);
  gsmReady_flag = 0;
  gsmReady_time = millis()/1000;
  gsm_turning_on = 1;

}

void gsmOff(){
  Serial.println("in gsmOff");
  digitalWrite(GSM_POWER, LOW);
  gsmReady_flag = 0;
}

void restartGSM(){
  gsmOff();
  delay(1000);
  gsmOn();
}

int check_battery(){
    // put your main code here, to run repeatedly:
  int val = 0;
  float bat;
  
  for (int i = 0; i < 20; i++){
    val += analogRead(BATTERY_IN);
  }
  val = val / 20;
  bat = (val*17.81)/1023;
  
//  Serial.print(val);//Serial.print('\t');Serial.println(bat);
  int per_bat = map(bat*100, 943, 1153, 1, 100);
//  Serial.print('\t');Serial.print(per_bat);
  return per_bat;
}

void arm_trig(){
  Serial.println(F("arm_trig"));
  digitalWrite(PAIR_LED, HIGH);
  if(!trigger_armed && !pre_trigger_flag && !alarm_on){
    pre_alarm_timer = millis()/1000;
    pre_trigger_flag = true;
  }
  attachInterrupt(digitalPinToInterrupt(TRIGGER), [] {
    if (ButtonPressed1 += (millis() - DebounceTimer1) >= (delayTime1 )) {
      DebounceTimer1 = millis();
      if (millis() - lastInterrupt1 > delayRepeatTime1)
      {
        state1 = !state1;
        lastInterrupt1 = millis();
        disarm_trig();
      }
    }
  }, RISING);
  
}

void disarm_trig(){
  Serial.println(F("disarm_trig"));
  if(pre_trigger_flag && !trigger_armed && !alarm_on && !device_not_ready){
    pre_trigger_flag = false;
    digitalWrite(PAIR_LED, LOW);
  }
  if(trigger_armed && !alarm_on && !device_not_ready){
    alarm_on = true;
    trigger_armed = false;
    sms_alart = true;
    trigger_type = 1;
    activate_alarm();
    //last_call_time = (millis()/1000)+3;
  }
  attachInterrupt(digitalPinToInterrupt(TRIGGER), [] {
    if (ButtonPressed1 += (millis() - DebounceTimer1) >= (delayTime1 )) {
      DebounceTimer1 = millis();
      if (millis() - lastInterrupt1 > delayRepeatTime1)
      {
        state1 = !state1;
        lastInterrupt1 = millis();
        arm_trig();
      }
    }
  }, FALLING);
  
}

bool drill_detection() {
//  Serial.println("drill_detection");
  uint16_t sensor_value = 0;
  uint8_t dril_try = 0;
  const uint8_t threshhold = 100;
  const uint16_t threshhold_dril = 14000;
  float pizzo_read_time = 1.00;
  unsigned long pizzo_lastmill;
  bool pizzo_active = false;
  delay(100);
//  Serial.println(analogRead(PIZO_SENSOR));
  if (analogRead(PIZO_SENSOR) >= threshhold ) {
    pizzo_active = true;
    pizzo_lastmill = millis();
    while (pizzo_active == true && ((millis() - pizzo_lastmill) / 1000) < pizzo_read_time &&  dril_try <= 2) {
      sensor_value += analogRead(PIZO_SENSOR);
      Serial.print("  Final :::::::"); Serial.print(sensor_value);Serial.print('\t');Serial.print(analogRead(PIZO_SENSOR));Serial.print('\t');Serial.print("drill try:");Serial.println(dril_try);
      if ( sensor_value > threshhold_dril) {
        dril_try++;
        sensor_value = 0;
        pizzo_lastmill = millis();
      }
      
      if (dril_try == 2) {
        
        Serial.print("  Final :::::::"); Serial.print(sensor_value);Serial.print('\t');Serial.print(analogRead(PIZO_SENSOR));Serial.print('\t');Serial.print("drill try:");Serial.println(dril_try);
        sensor_value = 0;
        pizzo_active = false;
        Serial.println("Drill detected !!");
        delay(1000);
        return true;
      }
    }
    return false;
  }
  return false;
}

//void pair_func1(){
//  Serial.println(F("pair_func1"));
//  button_press_timer = millis()/1000;
//  attachInterrupt(digitalPinToInterrupt(PAIR_PIN), [] {
//    if (ButtonPressed2 += (millis() - DebounceTimer2) >= (delayTime2 )) {
//      DebounceTimer2 = millis();
//      if (millis() - lastInterrupt2 > delayRepeatTime2)
//      {
//        state2 = !state2;
//        lastInterrupt2 = millis();
//        pair_func2();
//  //        Serial.println("pair mode on");
//      }
//    }
//  }, RISING);
//}
//
//void pair_func2(){
//  Serial.println(F("pair_func2"));
//  if( (((millis()/1000)-button_press_timer) >= 10) ){
//    Serial.println(F("long press"));
//    reset_func = true;
//    pair_mode = false;
//  }else if( (((millis()/1000)-button_press_timer) < 10) ){
//    Serial.println(F("short press"));
//    pair_mode = true;
//    
//  }
//  
//  attachInterrupt(digitalPinToInterrupt(PAIR_PIN), [] {
//    if (ButtonPressed2 += (millis() - DebounceTimer2) >= (delayTime2 )) {
//      DebounceTimer2 = millis();
//      if (millis() - lastInterrupt2 > delayRepeatTime2)
//      {
//        state2 = !state2;
//        lastInterrupt2 = millis();
//        pair_func1();
////        Serial.println("pair mode on");
//      }
//    }
//  }, FALLING);
//}

void beep(){
//  Serial.println("beep");
  digitalWrite(BUZZER, HIGH);
  delay(100);
  digitalWrite(BUZZER, LOW);
  delay(100);
}

void long_beep(){
//  Serial.println("long_beep");
  digitalWrite(BUZZER, HIGH);
  delay(100);
  digitalWrite(BUZZER, LOW);
  delay(150);
  digitalWrite(BUZZER, HIGH);
  delay(150);
  digitalWrite(BUZZER, LOW);
  delay(100);
}

void activate_alarm(){
  Serial.println("activate_alarm");
  digitalWrite(BUZZER, HIGH);
}

void deactivate_alarm(){
  Serial.println("deactivate_alarm");
  digitalWrite(BUZZER, LOW);
}

void pair_led_blink(){
  digitalWrite(PAIR_LED, HIGH);
  delay(100);
  digitalWrite(PAIR_LED, LOW);
  delay(50);
}

void network_led_red(bool state){
  digitalWrite(NET_RED, state);
}

void network_led_blue(bool state){
  digitalWrite(NET_BLUE, state);
}

void battery_led_red(bool state){
  digitalWrite(BAT_RED, state);
}

void battery_led_green(bool state){
  digitalWrite(BAT_GREEN, state);
}













//
