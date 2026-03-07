void loop() {

  webSocket.loop();
  // put your main code here, to run repeatedly:
  if (device_not_ready) {
    device_not_ready = false;
    beep();
    delay(200);
    beep();
    delay(200);
    beep();
  }

  // if (!pair_mode && gsmReady_flag && !device_not_ready) {
  //   check_for_call();
  // }

  //  checkSMSToConfigure();

  // if( ((millis()/1000 - last_sms_check) > call_check_interval) && !alarm_on && !pair_mode && gsmReady_flag){
  //   checkSMSToConfigure();
  //   last_sms_check = millis()/1000;
  // }


  if (gsm_turning_on) {



    //    Serial.println("GSM turning on");
    //sky();
    if ((millis() / 1000 - gsmReady_time) > gsm_interval) {
      Serial.println("GSM is on");
      gsmReady_flag = 1;
      gsm_turning_on = 0;
      setup_gsm();
    }
  }

  if (!device_not_ready && pre_trigger_flag && (((millis() / 1000) - pre_alarm_timer) > 5) && !alarm_on && !pair_mode) {
    //    Serial.println(F("alarm activated!"));
    trigger_armed = true;
    pre_trigger_flag = false;

    //    gsmOn();        //===================================
    //    nrf_listening_mode(); //=============================
    long_beep();
    digitalWrite(PAIR_LED, LOW);
  }

  if (!alarm_on) {
    if (trigger_armed) {
      device_status = "armed";
    } else {
      device_status = "disarmed";
    }
  }


  if (alarm_on && sms_alart) {
    String message = "Theft alart!! Please contact authorities and take action accordingly";
    String temp = "\"";
    temp += num1;
    temp += "\"";
    send_Sms(message, temp);
    temp = "\"";
    temp += num2;
    temp += "\"";
    if (!(temp.length() < 11)) {
      send_Sms(message, temp);
    }
    temp = "\"";
    temp += num3;
    temp += "\"";
    if (!(temp.length() < 11)) {
      send_Sms(message, temp);
    }
    sms_alart = false;
    call_number(num1);
    last_call_time = millis() / 1000;
  }

  if (alarm_on && (((millis() / 1000) - last_call_time) > call_interval)) {
    call_number(num1);
    last_call_time = millis() / 1000;
  }



  if (!alarm_on && (((millis() / 1000) - last_ss_check) > ss_check_interval && gsmReady_flag)) {
    if (gsmReady_flag) {
      check_signal();
      Serial.println(signal_);
    } else {
      signal_ = "offline";
    }
    last_ss_check = millis() / 1000;
  }

  if (!alarm_on && (((millis() / 1000) - last_battery_check) > battery_check_interval)) {

    battery = check_battery();
    Serial.println("battery: " + String(battery) + "%");
    if (battery <= 30) {
      battery_led_red(1);
      battery_led_green(0);
    } else {
      battery_led_red(0);
      battery_led_green(1);
    }
    delay(150);
    last_ss_check = millis() / 1000;
    battery_led_red(0);
    battery_led_green(0);

    last_battery_check = millis() / 1000;
  }

  if (!alarm_on && !pre_trigger_flag && !trigger_armed && pair_mode) {
    pair_mode = false;
    beep();
    nrf_peer_setup();
    nrf_listening_mode();  //=======================
  }

  if (!alarm_on && !pre_trigger_flag && !pair_mode && trigger_armed) {
    uint8_t node_pipe = 0;
    char ret[5] = "";
    memset(ret, '\0', sizeof(ret));
    if (radio.available(&node_pipe)) {
      if ((node_pipe >= 1) && (node_pipe <= 4)) {
        radio.read(ret, sizeof(ret));
        Serial.print(F("pipe: "));
        Serial.print(node_pipe);
        Serial.print(F(", msg: "));
        Serial.println(ret);
        if ((ret[0] == '1')) {
          if (trigger_armed && !alarm_on) {
            alarm_on = true;
            trigger_armed = false;
            sms_alart = true;
            trigger_type = 2;
            activate_alarm();
            last_call_time = (millis() / 1000) + 3;
          }
        }
      }
    }
  }

  if (!alarm_on && trigger_armed && !pair_mode) {
    if (drill_detection()) {
      alarm_on = true;
      trigger_armed = false;
      sms_alart = true;
      trigger_type = 2;
      activate_alarm();
      last_call_time = (millis() / 1000) + 3;
    }
  }

  //  if(reset_func){   //=====================================
  ////    format();
  ////    ESP.restart();
  //    SPIFFS.remove("/node_data.txt");
  //    SPIFFS.remove("/device_data.txt");
  //    ESP.restart();
  //  }
}
