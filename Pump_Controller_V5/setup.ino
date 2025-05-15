void setup() {

  Serial.begin(115200);

  pinMode(DetectRelay, INPUT);
  pinMode(OnRelay, OUTPUT);
  pinMode(OffRelay, OUTPUT);
  pinMode(OnLED, OUTPUT);
  pinMode(OffLED, OUTPUT);
  pinMode(ForbidLED, OUTPUT);

  digitalWrite(OnLED, LOW);
  digitalWrite(OffLED, LOW);
  digitalWrite(ForbidLED, LOW);

  digitalWrite(OnRelay, HIGH);
  digitalWrite(OffRelay, HIGH);

  pinMode(SS, OUTPUT);
  pinMode(DI0, INPUT);

  //  afio_cfg_debug_ports(AFIO_DEBUG_SW_ONLY);
  //  afio_remap(AFIO_REMAP_SPI1);
  //
  //  gpio_set_mode(GPIOB, 3, GPIO_AF_OUTPUT_PP);
  //  gpio_set_mode(GPIOB, 4, GPIO_INPUT_FLOATING);
  //  gpio_set_mode(GPIOB, 5, GPIO_AF_OUTPUT_PP);

  LoRa.setPins(SS, RST, DI0);

#if 1
  if (!LoRa.begin(433E6)) {
    delay(2000);
  }
#else
  while (!LoRa.begin(433E6)) {
    delay(2000);
  }
#endif
  LoRa.setSyncWord(0xA5);
  LoRa.setSpreadingFactor(7);
  LoRa.setSignalBandwidth(250E3);
  LoRa.setCodingRate4(5);
  LoRa.enableCrc();
  Serial.println("Jump to main Loop");

}
