void setup_nrf(){
//  Serial.println(F("setup_nrf"));
  radio.begin();
  radio.setPayloadSize(20);
  radio.setDataRate(RF24_2MBPS);
  radio.setChannel(2);
//  radio.setAutoAck(1);
  radio.setPALevel(RF24_PA_MIN);
//  radio.enableAckPayload();               // Allow optional ack payloads
//  radio.setRetries(0,15);
//  radio.powerUp();
}


void nrf_listening_mode() {
//  Serial.println(F("nrf_listening_mode"));
  setup_nrf();
  radio.stopListening();
  bool flag = false;
  for(uint8_t i = 0; i < 4; i++){
    if(node_list[i] != 9){
      flag = true;
      char pipe_add[7] = "";
      snprintf(pipe_add, sizeof(pipe_add), "%s%d", imei, node_list[i]);
      Serial.println(pipe_add);
      uint64_t address = stringToUint_64(pipe_add);
      radio.openReadingPipe(node_list[i], address);
    }
  }
  if(flag){
    radio.startListening();
    radio.printDetails();
    
  }
}


bool nrf_peer_setup() {
  Serial.println(F("nrf_peer_setup"));
  char pair_command[13]="";// = "PRQ-670347-1";
  memset(pair_command,'\0',sizeof(pair_command));

  uint8_t node_num = 0; 
  for(uint8_t i = 0; i < 4; i++){
    if(node_list[i] == 9){
      node_num = i+1;
      break;
    }
  }
  Serial.print("node number: ");Serial.println(node_num);
  if(node_num == 0){
    Serial.println(F("no node space available"));
    beep();
    delay(100);
    beep();
    delay(100);
    beep();
//    SPIFFS.remove("/node_data.txt"); //==================
//    ESP.restart(); //=====================
    return false;
  }
  
  snprintf(pair_command, sizeof(pair_command), "PRQ-%s-%d",imei, node_num);
//  Serial.println(pair_command);
  

  delay(500);
  setup_nrf();
  radio.openWritingPipe(peer_pipe_tx);
//  radio.openReadingPipe(1, peer_pipe_rx);
  uint16_t pair_start_time = millis()/1000;
  
  uint8_t pipe;
  char pair_response[15] = "";  
  memset(pair_response, '\0', sizeof(pair_response));
  bool data_sent = false;
  char data_1[30] = "";
  memset(data_1, '\0', sizeof(data_1));
  
  int counter = 0;
  while(true){
    pair_led_blink();
    
    if(data_sent){
      if(radio.available(&pipe)){
//        Serial.println(pipe);
        if(pipe == 1){
//          Serial.println("got response");
          radio.read(pair_response, 14);
          Serial.println(pair_response);
          strcpy(data_1, pair_response);
          char* pointer1;
          char* pointer2;
          pointer2 = strtok_r(data_1, "-", &pointer1);
          if( (strcmp(data_1, "PRQA") == 0) ){
            Serial.println(F("cmd matched"));
            strtok_r(pointer1,"-",&pointer1);
            uint8_t node_num = atoi(pointer1);
            Serial.print("node_num: ");Serial.println(node_num);
            node_list[node_num-1] = node_num;
            set_node_list();
            radio.stopListening();
            radio.closeReadingPipe(1);
            beep();
            return true;
          }
        }else{
          continue;
        }
      }
      //delay(1000);
    }else{
      bool stat = radio.write(pair_command, 13);
      Serial.println(stat);
      delay(200);//130
      counter++;
      if(stat || counter > 30){
        Serial.println(F("now listening.."));
        data_sent = true;
//        delay(500);
        setup_nrf();
        radio.openReadingPipe(1, peer_pipe_rx);
        radio.printDetails();
        radio.startListening();
        while(radio.available()){
          uint64_t blank;
          radio.read(&blank,sizeof(blank));
        }
      }
    }
    
    if( ((millis()/1000)-pair_start_time) > 30 ){
      radio.stopListening();
      radio.closeReadingPipe(1);
      beep();
      delay(100);
      beep();
      delay(100);
      beep();
      return false;
    }
  }
  
}

uint64_t stringToUint_64(char* value) {
  uint8_t len = strlen(value);

  uint64_t uint64Value = 0x0;
  for (int i = 0; i <= len - 1; i++) {
    char charValue = value[i];

    uint64Value = 0x10 * uint64Value;
    uint64Value += stringToHexInt(charValue);
  }

  return uint64Value;
}

int stringToHexInt(char value) {
  switch (value) {
    case '0':
      return 0;
      break;
    case '1':
      return 0x1;
      break;
    case '2':
      return 0x2;
      break;
    case '3':
      return 0x3;
      break;
    case '4':
      return 0x4;
      break;
    case '5':
      return 0x5;
      break;
    case '6':
      return 0x6;
      break;
    case '7':
      return 0x7;
      break;
    case '8':
      return 0x8;
      break;
    case '9':
      return 0x9;
      break;
    case 'A':
    case 'a':
      return 0xA;
      break;
    case 'B':
    case 'b':
      return 0xB;
      break;
    case 'C':
    case 'c':
      return 0xC;
      break;
    case 'D':
    case 'd':
      return 0xD;
      break;
    case 'E':
    case 'e':
      return 0xE;
      break;
    case 'F':
    case 'f':
      return 0xF;
      break;
  }
  return -1;
}

















//
