bool check_for_call(){
  bool call_flag;
  String gsm_data; // to hold incomming communication from GSM module
  while(gsmSerial.available())
  {
    char c=gsmSerial.read();
    gsm_data+=c;
    delay(10);
  }
  if(!call_flag) // if call is not in connected, checking for ring
  {
    int x=gsm_data.indexOf("RING");
    if(x>-1){
      char data_[gsm_data.length()+1];
      char *pointer;
      memset(data_, '\0', sizeof(data_));
      strcpy(data_, gsm_data.c_str());

      strtok_r(data_,"+",&pointer);
      strtok_r(pointer,"+",&pointer);
      String caller_number = strtok_r(pointer,"\"",&pointer);
      Serial.println("call from " + caller_number);
      if(caller_number.equalsIgnoreCase(num1)){
        gsmSerial.println("ATA");
        delay(100);
        gsmSerial.println("ATH");
        if(alarm_on){
          Serial.println("alarm deactivated! 1");
          alarm_on = false;
          trigger_armed = false;
          deactivate_alarm();
//          if(!digitalRead(TRIGGER)){
//            arm_trig();
//          }
          if(trigger_type == 2){
            trigger_armed = true;
          }
        }else if(trigger_armed){
          Serial.println("device disarmed");
          trigger_armed = false;
          trigger_type = 0;
//          gsmOff(); //=========================
          beep();
        }
        return true;
      }
      call_flag=1;
    }
  }
  return false;
}

//11:07:00.480 -> RING
//11:07:00.527 -> 
//11:07:00.527 -> +CLIP: "+8801966077200",145,"",0,"",0



bool call_number(String number){
  char cmd[50];
  Serial.println("calling...");
  snprintf(cmd, sizeof(cmd), "ATD+ %s;",number.c_str());
  Serial.println(cmd);
  if(sendATcommand(cmd, "OK", 2000)){

    //check if call connected
    //if received then close call
    //if received then call again
    delay(1000);
    while( (sendATcommand("AT+CLCC", "+CLCC: 1,0,2", 1000)) || (sendATcommand("AT+CLCC", "+CLCC: 1,0,3", 1000)) )delay(500);
    
    if( (sendATcommand("AT+CLCC", "+CLCC: 1,0,0", 1000)) || ((sendATcommand("AT+CLCC", "+CLCC: 1,0,1", 1000))) ){
      gsmSerial.println("ATH");
      Serial.println("call accepted!!");
      return true;
    }else{
      Serial.println("call never accepted");
      return false;
    }
        
    
  }else{
    Serial.println("call not possible");
    return false;
  }
  
}


bool setup_gsm(){
  if(sendATcommand("AT", "OK", 2000)){
    while(!sendATcommand("AT+CREG?", "+CREG: 0,1", 5000));
    if(sendATcommand("AT+CLIP=1", "OK", 2000)){
      if(sendATcommand("ATE0", "OK", 2000)){
        delay(2000);
        return true;
      }
    }else{
      return false;
    }
  }else{
    return false;
  }
  
}

bool get_number(String& s){
  Serial.println("get_number");
  while(gsmSerial.available()){
    char c = gsmSerial.read();
  }
  String cmd = "AT+CUSD=1, \"2\"";
  gsmSerial.flush();
  gsmSerial.println(cmd);
  char ret[50];
  memset(ret,'\0',sizeof(ret));
  int index = 0;
  
  delay(1000);
  while(!gsmSerial.available());
  while(true){
    if(gsmSerial.available()){
      ret[index] = gsmSerial.read();
      if(index > 40){
        Serial.println("bal amr");
        break;
//        return false;
      }
      index++;
    }
  }
  Serial.println(ret);
  char* pointer;
  strtok_r(ret, ":", &pointer);
  strtok_r(pointer, ":", &pointer);
  s = strtok_r(pointer, "\"", &pointer);
  Serial.println(s);
  
  if(s.length() >= 13 ){
    return true;
  }else{
    return false;
  }

  delay(500);
  
}

bool get_IMEI(String& s){
  Serial.println("get_IMEI");
  while(gsmSerial.available()){
    char c = gsmSerial.read();
  }
  String cmd = "AT+GSN";
  gsmSerial.println(cmd);
  char ret[50];
  memset(ret,'\0',sizeof(ret));
  uint8_t index = 0;
  
  delay(1000);
  while(!gsmSerial.available());
  while(true){
    if(gsmSerial.available()){
      ret[index] = gsmSerial.read();
      if(index > 20){
        break;
      }
      index++;
    }
  }
  char* temp;
  char* pointer;
  strtok_r(ret, "\n", &pointer);
  temp = strtok_r(pointer, "\n", &pointer);
  //865067025393391
  if(strlen(temp) < 15){
    return false;
  }

//  Serial.println(strlen(temp));
  s = "";
  s += temp[strlen(temp) - 6];
  s += temp[strlen(temp) - 5];
  s += temp[strlen(temp) - 4];
  s += temp[strlen(temp) - 3];
  s += temp[strlen(temp) - 2];
  
  
  Serial.println(s);
  if(s.length()<5){
    return false;
  }
  return true;
}

void check_signal(){
  Serial.println("check_signal");
  while(gsmSerial.available()){
    char c = gsmSerial.read();
  }
  String cmd = "AT+CSQ";
  gsmSerial.println(cmd);
  char ret[50];
  memset(ret,'\0',sizeof(ret));
  int index = 0;
  
  delay(100);
  while(!gsmSerial.available());
  while(true){
    if(gsmSerial.available()){
      ret[index] = gsmSerial.read();
//      Serial.println(ret);
      if(index > 9){
        break;
      }
      index++;
    }
  }
  Serial.println(ret);
  int rssi = 0;
  char* pointer;
  strtok_r(ret, ": ", &pointer);
  rssi = atoi(strtok_r(pointer, ",", &pointer));
  if((rssi <= 2)||(rssi > 40)){
      signal_ = "Bad";
      network_led_blue(0);
      network_led_red(1);
    }else if((rssi >= 3)&&(rssi < 10)){
      signal_ = "Marginal";
      network_led_blue(1);
      network_led_red(1);
    }else if((rssi >= 10)&&(rssi < 15)){
      signal_ = "OK";
      network_led_blue(1);
      network_led_red(0);
    }else if((rssi >= 15)&&(rssi < 20)){
      signal_ = "Good";
      network_led_blue(1);
      network_led_red(0);
    }else if((rssi >= 20)&&(rssi <= 40)){
      signal_ = "Excellent";
      network_led_blue(1);
      network_led_red(0);
    }
    delay(100);
  network_led_blue(0);
  network_led_red(0);
}













//
