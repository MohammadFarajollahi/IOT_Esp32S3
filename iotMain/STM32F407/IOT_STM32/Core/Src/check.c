

void Esp_Check(){
  
  if (strstr(char_test1, "Check Stm32") != NULL)
  {
    show_uart("ESP32 Check");
    send_atcammand_Esp32("im ok");
  }
  
  //******RELE1******
  if (strstr(char_test1, "Rele1 On") != NULL)
  {
    show_uart("Rele1 ---> On");
    HAL_GPIO_WritePin(Rele1_GPIO_Port, Rele1_Pin, GPIO_PIN_SET);
  }
  
    if (strstr(char_test1, "Rele1 Off") != NULL)
  {
    show_uart("Rele1 ---> Off");
    HAL_GPIO_WritePin(Rele1_GPIO_Port, Rele1_Pin, GPIO_PIN_RESET);
  }
  
    //******RELE1******
  if (strstr(char_test1, "Rele2 On") != NULL)
  {
    show_uart("Rele2 ---> On");
    HAL_GPIO_WritePin(Rele2_GPIO_Port, Rele2_Pin, GPIO_PIN_SET);
  }
  
    if (strstr(char_test1, "Rele2 Off") != NULL)
  {
    show_uart("Rele2 ---> Off");
    HAL_GPIO_WritePin(Rele2_GPIO_Port, Rele2_Pin, GPIO_PIN_RESET);
  }
  
    //******RELE3******
  if (strstr(char_test1, "Rele3 On") != NULL)
  {
    show_uart("Rele3 ---> On");
    HAL_GPIO_WritePin(Rele3_GPIO_Port, Rele3_Pin, GPIO_PIN_SET);
  }
  
    if (strstr(char_test1, "Rele3 Off") != NULL)
  {
    show_uart("Rele3 ---> Off");
    HAL_GPIO_WritePin(Rele3_GPIO_Port, Rele3_Pin, GPIO_PIN_RESET);
  }
  
    //******RELE4*****
  if (strstr(char_test1, "Rele4 On") != NULL)
  {
    show_uart("Rele4 ---> On");
    HAL_GPIO_WritePin(Rele4_GPIO_Port, Rele4_Pin, GPIO_PIN_SET);
  }
  
    if (strstr(char_test1, "Rele4 Off") != NULL)
  {
    show_uart("Rele4 ---> Off");
    HAL_GPIO_WritePin(Rele4_GPIO_Port, Rele4_Pin, GPIO_PIN_RESET);
  }
  
    //******RELE5*****
  if (strstr(char_test1, "Rele5 On") != NULL)
  {
    show_uart("Rele5 ---> On");
    HAL_GPIO_WritePin(Rele5_GPIO_Port, Rele5_Pin, GPIO_PIN_SET);
  }
  
    if (strstr(char_test1, "Rele5 Off") != NULL)
  {
    show_uart("Rele5 ---> Off");
    HAL_GPIO_WritePin(Rele5_GPIO_Port, Rele5_Pin, GPIO_PIN_RESET);
  }
  
     //******RELE6*****
  if (strstr(char_test1, "Rele6 On") != NULL)
  {
    show_uart("Rele6 ---> On");
    HAL_GPIO_WritePin(Rele6_GPIO_Port, Rele6_Pin, GPIO_PIN_SET);
  }
  
    if (strstr(char_test1, "Rele6 Off") != NULL)
  {
    show_uart("Rele6 ---> Off");
    HAL_GPIO_WritePin(Rele6_GPIO_Port, Rele6_Pin, GPIO_PIN_RESET);
  }
  
  
}

