//===========================
// UART Rx Callback
//===========================
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
  if (huart->Instance == USART1)
  {    
    if(rx_index1 >= RX_BUFFER_SIZE -1){    
      rx_index1 = 0;
    }       
    if (rx_index1 < RX_BUFFER_SIZE - 1)
    {
      rx_buffer1[rx_index1++] = rx_data1;
      uartTimeTest = 0;
      UartTrig = 1;
    }   
    HAL_UART_Receive_IT(&huart1, &rx_data1, 1);
  }
  
  //****************uart3******************
   if (huart->Instance == USART3)
  {    
    if(rx_index3 >= RX_BUFFER_SIZE3 -1){    
      rx_index3 = 0;
    }       
    if (rx_index3 < RX_BUFFER_SIZE3 - 1)
    {
      rx_buffer3[rx_index3++] = rx_data3;
      uartTimeTest3 = 0;
      UartTrig3 = 1;
    }   
    HAL_UART_Receive_IT(&huart3, &rx_data3, 1);
  }
}


void ESP32_Uart(void)
{  
  uint32_t now = HAL_GetTick();
  if (now - last_time >= 100)
  {
    last_time = now;  // ریست تایمر
    ++uartTimeTest;
  }
  
  if(uartTimeTest >=2 && UartTrig == 1){
    uartTimeTest = 0;
    char *token;
    char *rest = (char*)rx_buffer1;
    while ((token = strtok_r(rest, "\r\n", &rest)) != NULL)
    { 
      snprintf(char_test1, sizeof(char_test1), "%s\r\n", token);
      //show_uart2(char_test1);
      Esp_Check();
    }
    UartTrig=0;
    memset(rx_buffer1, 0, sizeof(rx_buffer1));
    rx_index1 = 0; 
  }
}


void Sim800_Uart(void)
{  
  uint32_t now = HAL_GetTick();
  if (now - last_time3 >= 100)
  {
    last_time3 = now;  // ریست تایمر
    ++uartTimeTest3;
  }
  
  if(uartTimeTest3 >=2 && UartTrig3 == 1){
    uartTimeTest3 = 0;
    char *token;
    char *rest = (char*)rx_buffer3;
    while ((token = strtok_r(rest, "\r\n", &rest)) != NULL)
    { 
      snprintf(char_test3, sizeof(char_test3), "%s\r\n", token);
      show_uart2(char_test3);
      Sim800_Check();
    }
    UartTrig3=0;
    memset(rx_buffer3, 0, sizeof(rx_buffer3));
    rx_index3 = 0; 
  }
}