int8_t deleteSMS(byte smsNo) // Function to Delete Read SMSs
{
  if (smsNo > 0)
  {
    Serial.println("deleting: " + String(smsNo));
    snprintf(aux_str,sizeof(aux_str),"AT+CMGD=%d",smsNo);
    
    if(sendATcommand(aux_str,"OK", 5000)){
      Serial.println("deleted");
    }else{
      Serial.println("not deleted");
    }
    
  }
}

int8_t sendReturnSms(char *message) // Function to Send Confirmation SMS
{
  Serial.println("sendReturnSms");
  snprintf(aux_str, sizeof(aux_str), "AT+CMGS=%s",smsSIMNumber.c_str());
  Serial.println("sending to: " + smsSIMNumber);
  answer = sendATcommand(aux_str, ">", 2000);
  if (answer == 1)
  {
    gsmSerial.println(message);
    gsmSerial.write(0x1A);
    answer = sendATcommand("", "OK", 20000);
    if (answer == 1)
    {
        return 1;    
    }
  }
}

int8_t send_Sms(String message, String number ) // Function to Send Confirmation SMS
{
  Serial.println("send_Sms");
  snprintf(aux_str, sizeof(aux_str), "AT+CMGS=%s", number.c_str());
  Serial.println("sending to: " + smsSIMNumber);
  answer = sendATcommand(aux_str, ">", 2000);
  if (answer == 1)
  {
    gsmSerial.println(message);
    gsmSerial.write(0x1A);
    answer = sendATcommand("", "OK", 20000);
    if (answer == 1)
    {
        return 1;    
    }
  }
}

int8_t sendATcommand(char* ATcommand, char* expected_answer1, unsigned int timeout) // Function to Communicate with GSM
{
  uint8_t x=0;
  char response[50];
  unsigned long previous;
  answer = 0;
  memset(response,'\0',sizeof(response));// Initialize the string
  delay(100);
  Serial.println(ATcommand);
  while( gsmSerial.available() > 0) gsmSerial.read();
  gsmSerial.println(ATcommand);    // Send the AT command 
  x = 0;
  previous = millis();
  // this loop waits for the answer
  do{
    if(gsmSerial.available() != 0)
    {    
      response[x] = gsmSerial.read();
      Serial.print(response[x]);
      x++;
      // check if the desired answer is in the response of the module
      if (strstr(response, expected_answer1) != NULL)    
      {
        answer = 1;
      }
      else if(x == 50)
      {
        x = 0;
        memset(response,'\0',sizeof(response));
      }
    }
    // Waits for the answer with time out
  }
  while((answer == 0) && ((millis() - previous) < timeout));
  Serial.println();
  Serial.println(response);
  return answer;
}
/*
 * general format ===> SSMT-command-password.
 * number set ===> SSMT-sn,num1,num2,num3-password.
 * password set ===> SSMT-sp,new_pass,old_pass-password.
 * status ===> SSMT-status-password.
 * reset node ==> SSMT-rn-password.
 * reset device ==> SSMT-rd-password.
*/




int checkSMSToConfigure() // Function to Deal with SMS Commands
{
//  Serial.println("in checkSMSToConfigure");
  char SMS[102];
  char message[160];
  answer = sendATcommand("AT+CMGF=1", "OK", 1000);
  if (answer == 1)
  {
    answer = sendATcommand("AT+CMGL=\"ALL\"", "+CMGL", 5000);
    unsigned long previous = millis();
    if (answer == 1)
    {
      int smsNumber;
      memset(SMS,'\0',sizeof(SMS));
      SMS[0]='+';
      SMS[1]='C';
      SMS[2]='M';
      SMS[3]='G';
      SMS[4]='L';
      
      answer = 0;
      byte smsCharCount = 5;
      while(gsmSerial.available() == 0);
      do
      {
        if(gsmSerial.available() > 0)
        {
          SMS[smsCharCount] = char(gsmSerial.read());
//          Serial.println(SMS);
          if(SMS[smsCharCount] == '\n')
          {
            Serial.print("SMS: ");Serial.println(SMS);
            char *smsRestPart;
            if (strstr(SMS,"+CMGL: ") != NULL)
            {
              strtok_r(SMS, ":",&smsRestPart);
              Serial.println("smsRestPart:"+ String(smsRestPart));
              smsNumber = atoi(strtok_r(smsRestPart, ", ",&smsRestPart));
              Serial.println("smsnumber: " + String(smsNumber));
              strtok_r(smsRestPart, "+",&smsRestPart);
              smsSIMNumber = "\"";
              smsSIMNumber += strtok_r(smsRestPart, ", ",&smsRestPart);
              Serial.println("smsSIMNumber: " + String(smsSIMNumber));
            }
            else if(strstr(SMS,"SSMT") != NULL) // Check The Initial Message Pattern
            {
              char *command;
              char *password;
              strtok_r(SMS,"-",&smsRestPart);
              command = strtok_r(smsRestPart,"-",&smsRestPart);
              Serial.print("command: ");Serial.println(command);
              if (strcmp(command,"status") == 0) // Status Command Sends All The Necessary Values 
              {
//                password = strtok_r(smsRestPart,",",&smsRestPart);//=================================
                password = strtok_r(smsRestPart,".",&smsRestPart);
                Serial.print("password: ");Serial.println(password);
                if (strcmp(password, dev_pass.c_str()) == 0)
                {
                  Serial.println("password matched!!");
                  String num_ = "\"";
                  num_ += num1;
                  num_ += "\"";
                  if( (num_.length() < 11) || (num_.equalsIgnoreCase(smsSIMNumber))){
                    Serial.println("password matched!!");
                    memset(message,'\0',sizeof(message));
                    //==================================================
                    snprintf(message, sizeof(message), "Device %s.\nPrimary number: %s\nTrusted numbers: %s\n%s\nSignal: %s,\npassword: %s\nbattery: %d%c",device_status, num1.c_str(), num2.c_str(),num3.c_str(), signal_.c_str(), dev_pass.c_str(), battery, '%');
                    //==================================================
                    Serial.print("message: ");Serial.println(message);
                    answer = sendReturnSms(message);
                    deleteSMS(smsNumber);
                    answer = 1;
                  }
                }
                else
                {
                  deleteSMS(smsNumber);
                  answer = 1;
                }             
              }else if (strstr(command, "sn")){
                char* pointer;
                strtok_r(command,",",&pointer);
//                Serial.println(smsRestPart);
                char* num1_ = strtok_r(pointer,",",&pointer);
                char* num2_ = strtok_r(pointer,",",&pointer);
                char* num3_ = strtok_r(pointer,"-",&pointer);
                password = strtok_r(smsRestPart,".",&pointer);
                Serial.println(num1_);
                Serial.println(num2_);
                Serial.println(num3_);
                Serial.println(password);
                
                if (strcmp(password,dev_pass.c_str()) == 0){
                  Serial.println("password matched!!");
                  String num_ = "\"";
                  num_ += num1;
                  num_ += "\"";
                  if( (num_.length() < 11) || (num_.equalsIgnoreCase(smsSIMNumber))){
                    num1 = num1_;
                    num2 = num2_;
                    num3 = num3_;
                    update_dev_data();
                    memset(message,'\0',sizeof(message));
                    //==================================================
                    snprintf(message, sizeof(message), "Operation Successful.\nPrimary number: %s\nTrusted number: %s\nTrusted number: %s",num1.c_str(), num2.c_str(), num3.c_str());
                    //==================================================
                  }else{
                    snprintf(message, sizeof(message), "Unauthorized number.");
                  }
                  Serial.print("message: ");Serial.println(message);
                  answer = sendReturnSms(message);
                  deleteSMS(smsNumber);
                  answer = 1;
                }else{
                  deleteSMS(smsNumber);
                  answer = 1;
                }   
              }else if(strstr(command, "sp")){
                char* pointer;
                strtok_r(command,",",&pointer);
                char* new_pass = strtok_r(pointer,",",&pointer);
                char* old_pass = pointer;
                password = strtok_r(smsRestPart,".",&pointer);
                Serial.print("new_pass: ");Serial.println(new_pass);
                Serial.println(old_pass);
                Serial.println(password);
                
                if (strcmp(password,dev_pass.c_str()) == 0){
                  String num_ = "\"";
                  num_ += num1;
                  num_ += "\"";
                  if( (num_.length() < 11) || (num_.equalsIgnoreCase(smsSIMNumber))){
                    dev_pass = new_pass;
                    update_dev_data();
                    memset(message,'\0',sizeof(message));
                    //==================================================
                    snprintf(message, sizeof(message), "Operation Successful. Password Changed!");
                    //==================================================
                  }else{
                    snprintf(message, sizeof(message), "Unauthorized number.");
                  }
                  Serial.print("message: ");Serial.println(message);
                  answer = sendReturnSms(message);
                  deleteSMS(smsNumber);
                  answer = 1;
                }else
                {
                  deleteSMS(smsNumber);
                  answer = 1;
                }
              }
              //==============
              else if (strstr(command, "rn")){
                password = strtok_r(smsRestPart,".",&smsRestPart);
                Serial.print("password: ");Serial.println(password);
                
                if (strcmp(password, dev_pass.c_str()) == 0)
                {
                  Serial.println("password matched!!");
                  String num_ = "\"";
                  num_ += num1;
                  num_ += "\"";
                  Serial.println(num_);
                  if( (num_.length() < 11) || (num_.equalsIgnoreCase(smsSIMNumber))){
                  
                    Serial.println("number matched!!");
                    memset(message,'\0',sizeof(message));
                    
                    if(SPIFFS.remove("/node_data.txt")){
                      snprintf(message, sizeof(message), "Node reset successful");
                    }else{
                      snprintf(message, sizeof(message), "Node reset unsuccessful");
                    }
                    
                    Serial.print("message: ");Serial.println(message);
                    answer = sendReturnSms(message);
                    deleteSMS(smsNumber);
                    answer = 1;
  
                    ESP.restart();
                  }
                }else{
                  deleteSMS(smsNumber);
                  answer = 1;
                }
                          
            }else if (strstr(command, "rd")){
                  
              password = strtok_r(smsRestPart,".",&smsRestPart);
              Serial.print("password: ");Serial.println(password);
              
              if (strcmp(password, dev_pass.c_str()) == 0)
              {
                Serial.println("password matched!!");
                String num_ = "\"";
                num_ += num1;
                num_ += "\"";
                if( (num_.length() < 11) || (num_.equalsIgnoreCase(smsSIMNumber))){
                
                  Serial.println("number matched!!");
                  memset(message,'\0',sizeof(message));
  
                  if(SPIFFS.remove("/device_data.txt")){
                    snprintf(message, sizeof(message), "device reset successful");
                  }else{
                    snprintf(message, sizeof(message), "device reset unsuccessful");
                  }
                  
                  Serial.print("message: ");Serial.println(message);
                  answer = sendReturnSms(message);
                  deleteSMS(smsNumber);
                  answer = 1;
  
                  ESP.restart();
                }
              }else{
                deleteSMS(smsNumber);
                answer = 1;
              }
            }
              //==============
              
            else{
              deleteSMS(smsNumber);
              answer = 1;
            }
                        
          }
          else{
            sendATcommand("AT", "OK", 3000);
            deleteSMS(smsNumber);
            answer = 1;
          }
            smsCharCount = -1;
            memset(SMS,'\0',sizeof(SMS));
          }
          else if (smsCharCount > 150)
          {
            smsCharCount = -1;
            memset(SMS,'\0',sizeof(SMS));
          }
          else if (strcmp(SMS, "OK") == 0 )
          {
            answer = 1;
            deleteSMS(smsNumber);
          }
          else if (strcmp(SMS, "ERROR") == 0 )
          {
            answer = 1;
          }
          smsCharCount++;
        }
      }while((answer == 0) && ((millis() - previous) < 15000));    
    }
    else
    {
      //restartGSM();
    }
  }
  else
  {
    //restartGSM();
  }

}
