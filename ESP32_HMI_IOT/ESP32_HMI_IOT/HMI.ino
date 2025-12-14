

void hmi() {
  float Hu = 60.5;
  float Temp2 = 20.5;

  Main_Register[Temp1_Adress + 0] = MAKE_8_FLOAT(tempC, 1);
  Main_Register[Temp1_Adress + 1] = MAKE_8_FLOAT(tempC, 0);
  Main_Register[Temp1_Adress + 2] = MAKE_8_FLOAT(tempC, 3);
  Main_Register[Temp1_Adress + 3] = MAKE_8_FLOAT(tempC, 2);

  Main_Register[Rotobat_Adress + 0] = MAKE_8_FLOAT(Hu, 1);
  Main_Register[Rotobat_Adress + 1] = MAKE_8_FLOAT(Hu, 0);
  Main_Register[Rotobat_Adress + 2] = MAKE_8_FLOAT(Hu, 3);
  Main_Register[Rotobat_Adress + 3] = MAKE_8_FLOAT(Hu, 2);

  Main_Register[Temp2_Adress + 0] = MAKE_8_FLOAT(Temp2, 1);
  Main_Register[Temp2_Adress + 1] = MAKE_8_FLOAT(Temp2, 0);
  Main_Register[Temp2_Adress + 2] = MAKE_8_FLOAT(Temp2, 3);
  Main_Register[Temp2_Adress + 3] = MAKE_8_FLOAT(Temp2, 2);

  int_register_send(count, Start_Adress);

  if (readSiteData == 1) {
//*************************OUT1********************
    if (Main_Register[Rele1_Adress + 1] == 1 && releState1 == 0) {
      Serial.println("HMI IN----->Rele1 On");
      releChange1 = 1;
      releState1 = 1;
      digitalWrite(Rele1, 1);
      SendState = 0;
      lastRead = 0;
      lastSend = 0;
    }

    if (Main_Register[Rele1_Adress + 1] == 0 && releState1 == 1) {
      Serial.println("HMI IN----->Rele1 Off");
      releChange1 = 1;
      releState1 = 0;
      digitalWrite(Rele1, 0);
      SendState = 0;
      lastRead = 0;
      lastSend = 0;
    }
    //*************************OUT2********************
    if (Main_Register[Rele2_Adress + 1] == 1 && releState2 == 0) {
      Serial.println("HMI IN----->Rele2 On");
      releChange2 = 1;
      releState2 = 1;
      digitalWrite(Rele2, 1);
      SendState = 0;
      lastRead = 0;
      lastSend = 0;
    }

    if (Main_Register[Rele2_Adress + 1] == 0 && releState2 == 1) {
      Serial.println("HMI IN----->Rele2 Off");
      releChange2 = 1;
      releState2 = 0;
      digitalWrite(Rele2, 0);
      SendState = 0;
      lastRead = 0;
      lastSend = 0;
    }
    //*************************OUT3********************
    if (Main_Register[Rele3_Adress + 1] == 1 && releState3 == 0) {
      Serial.println("HMI IN----->Rele3 On");
      releChange3 = 1;
      releState3 = 1;
      digitalWrite(Rele3, 1);
      SendState = 0;
      lastRead = 0;
      lastSend = 2;
    }

    if (Main_Register[Rele3_Adress + 1] == 0 && releState3 == 1) {
      Serial.println("HMI IN----->Rele3 Off");
      releChange3 = 1;
      releState3 = 0;
      digitalWrite(Rele3, 0);
      SendState = 0;
      lastRead = 0;
      lastSend = 2;
    }
  }
}