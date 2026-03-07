
void setup() {
  // put your setup code here, to run once:

  pinMode(BUZZER, OUTPUT);
  pinMode(GSM_POWER, OUTPUT);
  pinMode(BAT_RED, OUTPUT);
  pinMode(BAT_GREEN, OUTPUT);
  pinMode(NET_RED, OUTPUT);
  pinMode(NET_BLUE, OUTPUT);
  pinMode(PAIR_LED, OUTPUT);

  //  pinMode(PIR_SENSOR, INPUT);
  pinMode(PIZO_SENSOR, INPUT);
  pinMode(BATTERY_IN, INPUT);

  digitalWrite(PAIR_LED, HIGH);

  analogReadResolution(10);

  Serial.begin(115200);

  if (!SPIFFS.begin(true)) {
    Serial.println("An Error has occurred while mounting SPIFFS");
    delay(1000);
    ESP.restart();
  } else {
    Serial.println("SPIFFS successfull");
  }

  // format();
  // SPIFFS.remove("/node_data.txt");
  // SPIFFS.remove("/device_data.txt");

  Serial.println("Setup start!");
  gsmSerial.begin(9600);
  gsmOn();
  delay(16000);
  gsmReady_flag = 1;
  gsm_turning_on = 0;


  pinMode(TRIGGER, INPUT_PULLUP);
  attachInterrupt(
    digitalPinToInterrupt(TRIGGER), [] {
      if (ButtonPressed1 += (millis() - DebounceTimer1) >= (delayTime1)) {
        DebounceTimer1 = millis();
        if (millis() - lastInterrupt1 > delayRepeatTime1) {
          state1 = !state1;
          lastInterrupt1 = millis();
          arm_trig();
        }
      }
    },
    FALLING);

  pinMode(PAIR_PIN, INPUT_PULLUP);
  attachInterrupt(
    digitalPinToInterrupt(PAIR_PIN), [] {
      if (ButtonPressed2 += (millis() - DebounceTimer2) >= (delayTime2)) {
        DebounceTimer2 = millis();
        if (millis() - lastInterrupt2 > delayRepeatTime2) {
          state2 = !state2;
          lastInterrupt2 = millis();
          //        pair_func1();
          if (!alarm_on && !pre_trigger_flag && !trigger_armed) {
            pair_mode = true;
          }
          //        button_press_timer = millis()/1000;
          Serial.println("pair mode on");
        }
      }
    },
    FALLING);



  setup_gsm();

  if (!check_dev_sim()) {
    set_dev_sim();
    for (int i = 0; i < 90; i++) {
      deleteSMS(i);
    }
    while (!get_IMEI(imei))
      ;
  } else {
    String temp_num;
    bool s = get_number(temp_num);
    if (!dev_sim.equals(temp_num)) {
      while (true) {
        network_led_red(true);
        beep();
        Serial.println("sim swapped");
        delay(1000);
      }
    }
    while (!get_IMEI(imei))
      ;
  }

  if (!read_dev_data()) {
    device_not_ready = true;
  } else {
    device_not_ready = false;
  }

  setup_nrf();
  read_node_list();
  nrf_listening_mode();  //=============================

  check_signal();
  battery = check_battery();

  last_ss_check = millis() / 1000;
  last_battery_check = millis() / 1000;
  last_call_time = (millis() / 1000) + 3;

  Serial.print(F("dev_pass: "));
  Serial.println(dev_pass);
  Serial.print(F("num1: "));
  Serial.println(num1);
  Serial.print(F("num2: "));
  Serial.println(num2);
  Serial.print(F("num3: "));
  Serial.println(num3);
  Serial.print(F("dev_sim: "));
  Serial.println(dev_sim);
  Serial.print(F("imei: "));
  Serial.println(imei);

  if (!device_not_ready) {
    beep();
    delay(100);
    beep();
  }

  device_status = "disarmed";
  Serial.println("Setup Complete!");
  digitalWrite(PAIR_LED, LOW);
  //  gsmOff();  //============================


  // Create the mutex
  xMutex = xSemaphoreCreateMutex();
  if (xMutex == NULL) {
    Serial.println("Failed to create mutex!");
    while (1)
      ;
  }

  // Start tasks
  BaseType_t status;

#if defined(WIFI)

  status = xTaskCreate(WiFiTask, "WiFiTask", 1024 * 4, NULL, 3, NULL);
  if (status == pdPASS) {
    printf("WiFiTask created successfully\n");
  } else {
    printf("WiFiTask creation failed\n");
  }

  status = xTaskCreate(TCPReadTask, "TCPReadTask", 1024 * 4, NULL, 2, &tcpReadTaskHandle);
  if (status == pdPASS) {
    printf("TCPReadTask created successfully\n");
  } else {
    printf("TCPReadTask creation failed\n");
  }

#endif

  status = xTaskCreate(GSMTask, "GSMTask", 1024 * 4, NULL, 2, NULL);
  if (status == pdPASS) {
    printf("GSMTask created successfully\n");
  } else {
    printf("GSMTask creation failed\n");
  }

  status = xTaskCreate(checkSMSCall, "checkSMSCall", 1024 * 4, NULL, 1, NULL);
  if (status == pdPASS) {
    printf("checkSMSCall created successfully\n");
  } else {
    printf("checkSMSCall creation failed\n");
  }

  webSocket.begin(SERVER_IP, WS_PORT, "?client=device");
  webSocket.onEvent(webSocketEvent);
  webSocket.setReconnectInterval(5000);
  webSocket.enableHeartbeat(15000, 3000, 2);
}
