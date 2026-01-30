

void Esp_Check(){
  
  if (strstr(char_test1, "Check Stm32") != NULL)
  {
    show_uart("ESP32 Check");
    send_atcammand_Esp32("im ok");
  }
  
}

