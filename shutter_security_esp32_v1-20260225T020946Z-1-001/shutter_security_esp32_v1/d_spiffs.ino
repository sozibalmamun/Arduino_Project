//formats local storage
void format(){
  Serial.println("\n\n---BEFORE FORMATTING---");
  listAllFiles();
  SPIFFS.format();
  Serial.println("\n\n---AFTER FORMATTING---");
  listAllFiles();
}

//list available files
void listAllFiles(){
  File root = SPIFFS.open("/");
  File file = root.openNextFile();
  uint8_t count=0;
  while(file){
    Serial.print("FILE: ");
    Serial.println(file.name());
    file = root.openNextFile();
    count++;
  }
  Serial.print("total files : ");
  Serial.println(count);
}

//prints total file count
void fileCount(){
  File root = SPIFFS.open("/");
  File file = root.openNextFile();
  int count=0;
  while(file){
    count++;
    file = root.openNextFile();
  }
  Serial.print("total files : ");
  Serial.println(count);
}

bool read_dev_data(){
  Serial.println("update_dev_data");
  if(!SPIFFS.exists("/device_data.txt")){
    Serial.println("file not found");
    return false;
  }

  File file = SPIFFS.open("/device_data.txt");
  String s;
  while(file.available()){
    char c = file.read();
    s += c;
    if(s.length() > 120){
//      format();
      file.close();
      ESP.restart();
    }
  }
  file.close();
  Serial.println();
  Serial.println(s);

  char data_[s.length()+1];
  char *pointer;
  memset(data_, '\0', sizeof(data_));
  strcpy(data_, s.c_str());
  
  num1 = strtok_r(data_,"|",&pointer);
  num2 = strtok_r(pointer,"|",&pointer);
  num3 = strtok_r(pointer,"|",&pointer);
  String pass = pointer;
  if(pass.length() >= 5){
    dev_pass = pass;
  }else{
    dev_pass = "123456";
  }

  return true;
}

bool update_dev_data(){
  String s;
  s += num1;
  s += "|";
  s += num2;
  s += "|";
  s += num3;
  s += "|";
  s += dev_pass;

  Serial.println("opening file to write");
  File file = SPIFFS.open("/device_data.txt", FILE_WRITE);
  if(!file){
    Serial.println("failed saving data");
    return false;
  }
  file.print(s);
  file.close();
  device_not_ready = false;
  Serial.println("done saving data");
  return true;  
}


bool check_dev_sim(){
  Serial.println("update_dev_data");
  if(!SPIFFS.exists("/sim_data.txt")){
    Serial.println("file not found");
    return false;
  }

  File file = SPIFFS.open("/sim_data.txt");
  String s;
  while(file.available()){
    char c = file.read();
    s += c;
    if(s.length() > 50){
//      format();
      file.close();
      ESP.restart();
    }
  }
  file.close();
  Serial.println();
  Serial.print("SPIFF SIM Number: ");Serial.println(s);

  dev_sim = s;

  return true;
}

bool set_dev_sim(){
  bool set_sim = get_number(dev_sim);
  //delay(200);
  
  Serial.println("opening file to write");
  File file = SPIFFS.open("/sim_data.txt", FILE_WRITE);
  if(!file){
    Serial.println("failed saving data");
    return false;
  }
  file.print(dev_sim);
  Serial.print("Sim Number Writing: ");Serial.println(dev_sim);
  file.close();
  Serial.println("done saving data");
}

bool set_node_list(){
  String s = String(node_list[0]);
  s += "-";
  s += String(node_list[1]);
  s += "-";
  s += String(node_list[2]);
  s += "-";
  s += String(node_list[3]);
  Serial.println("opening file to write");
  File file = SPIFFS.open("/node_data.txt", FILE_WRITE);
  if(!file){
    Serial.println("failed saving data");
    return false;
  }
  file.print(s);
  file.close();
  Serial.println("done saving data");
}

bool read_node_list(){
  Serial.println("read_node_list");
  if(!SPIFFS.exists("/node_data.txt")){
    Serial.println("file not found");
    return false;
  }

  File file = SPIFFS.open("/node_data.txt");
  String s;
  while(file.available()){
    char c = file.read();
    s += c;
    if(s.length() > 50){
//      format();
      file.close();
      ESP.restart();
    }
  }
  file.close();
  Serial.println();
  Serial.println(s);
  
  char data_[s.length()+1];
  char *pointer;
  memset(data_, '\0', sizeof(data_));
  strcpy(data_, s.c_str());
  
  node_list[0] = atoi(strtok_r(data_,"-",&pointer));
  node_list[1] = atoi(strtok_r(pointer,"-",&pointer));
  node_list[2] = atoi(strtok_r(pointer,"-",&pointer));
  node_list[3] = atoi(pointer);

  return true;
}
