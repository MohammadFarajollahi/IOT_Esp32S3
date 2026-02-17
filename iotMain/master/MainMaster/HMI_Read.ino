void HMICheck() {
  if (releChange1 == 1) {
    releChange1 = 0;
    sendToServer2(mapIds2[0], ReleState1, "0");
  }

  if (releChange2 == 1) {
    releChange2 = 0;
    sendToServer2(mapIds2[1], ReleState2, "0");
  }

  if (releChange3 == 1) {
    releChange3 = 0;
    sendToServer2(mapIds2[2], ReleState3, "0");
  }

  if (releChange4 == 1) {
    releChange4 = 0;
    sendToServer2(mapIds2[3], ReleState4, "0");
  }

  if (releChange5 == 1) {
    releChange5 = 0;
    sendToServer2(mapIds2[4], ReleState5, "0");
  }

  if (releChange6 == 1) {
    releChange6 = 0;
    sendToServer2(mapIds2[5], ReleState6, "0");
  }
}

void hmi() {
  float Hu = 60.5;
  float Temp2 = 20.5;
  float tempC = 23.5;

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

  if (Main_Register[Save_Adress + 1] == 1) {

    if (Main_Register[LanMode_Adress + 1] == 1) {
      prefs.begin("ُSetting", false);
      LanMode = true;
      prefs.putBool("Lan", LanMode);
      Serial.print("Lan saved: ");
      Serial.println(LanMode);
      prefs.end();
    }
     if (Main_Register[LanMode_Adress + 1] == 0) {
      prefs.begin("ُSetting", false);
      LanMode = false;
      prefs.putBool("Lan", LanMode);
      Serial.print("Lan saved: ");
      Serial.println(LanMode);
      prefs.end();
    }
    int_register_send(0, Save_Adress);
  }

  //if (readSiteData == 1) {
  //*************************OUT1********************
  if (Main_Register[Rele1_Adress + 1] == 1 && ReleState1 == 0) {
    Serial.println("HMI IN----->Rele1 On");
    releChange1 = 1;
    ReleState1 = 1;
    //digitalWrite(Rele1, 1);
    hwSerial.println("Rele1 On");
  }

  if (Main_Register[Rele1_Adress + 1] == 0 && ReleState1 == 1) {
    Serial.println("HMI IN----->Rele1 Off");
    releChange1 = 1;
    ReleState1 = 0;
    //digitalWrite(Rele1, 0);
    hwSerial.println("Rele1 Off");
  }
  //*************************OUT2********************
  if (Main_Register[Rele2_Adress + 1] == 1 && ReleState2 == 0) {
    Serial.println("HMI IN----->Rele2 On");
    releChange2 = 1;
    ReleState2 = 1;
    //igitalWrite(Rele2, 1);
    hwSerial.println("Rele2 On");
  }

  if (Main_Register[Rele2_Adress + 1] == 0 && ReleState2 == 1) {
    Serial.println("HMI IN----->Rele2 Off");
    releChange2 = 1;
    ReleState2 = 0;
    //digitalWrite(Rele2, 0);
    hwSerial.println("Rele2 Off");
  }
  //*************************OUT3********************
  if (Main_Register[Rele3_Adress + 1] == 1 && ReleState3 == 0) {
    Serial.println("HMI IN----->Rele3 On");
    releChange3 = 1;
    ReleState3 = 1;
    //digitalWrite(Rele3, 1);
    hwSerial.println("Rele3 On");
  }

  if (Main_Register[Rele3_Adress + 1] == 0 && ReleState3 == 1) {
    Serial.println("HMI IN----->Rele3 Off");
    releChange3 = 1;
    ReleState3 = 0;
    //digitalWrite(Rele3, 0);
    hwSerial.println("Rele3 Off");
  }
  //*************************OUT4********************
  if (Main_Register[Rele4_Adress + 1] == 1 && ReleState4 == 0) {
    Serial.println("HMI IN----->Rele4 On");
    releChange4 = 1;
    ReleState4 = 1;
    //digitalWrite(Rele4, 1);
    hwSerial.println("Rele4 On");
  }

  if (Main_Register[Rele4_Adress + 1] == 0 && ReleState4 == 1) {
    Serial.println("HMI IN----->Rele4 Off");
    releChange4 = 1;
    ReleState4 = 0;
    //digitalWrite(Rele4, 0);
    hwSerial.println("Rele4 Off");
  }

  //*************************OUT5********************
  if (Main_Register[Rele5_Adress + 1] == 1 && ReleState5 == 0) {
    Serial.println("HMI IN----->Rele5 On");
    releChange5 = 1;
    ReleState5 = 1;
    //digitalWrite(Rele4, 1);
    hwSerial.println("Rele5 On");
  }

  if (Main_Register[Rele5_Adress + 1] == 0 && ReleState5 == 1) {
    Serial.println("HMI IN----->Rele5 Off");
    releChange5 = 1;
    ReleState5 = 0;
    //digitalWrite(Rele4, 0);
    hwSerial.println("Rele5 Off");
  }

  //*************************OUT5********************
  if (Main_Register[Rele6_Adress + 1] == 1 && ReleState6 == 0) {
    Serial.println("HMI IN----->Rele6 On");
    releChange6 = 1;
    ReleState6 = 1;
    //digitalWrite(Rele4, 1);
    hwSerial.println("Rele6 On");
  }

  if (Main_Register[Rele6_Adress + 1] == 0 && ReleState6 == 1) {
    Serial.println("HMI IN----->Rele6 Off");
    releChange6 = 1;
    ReleState6 = 0;
    //digitalWrite(Rele4, 0);
    hwSerial.println("Rele6 Off");
  }
  //}
}