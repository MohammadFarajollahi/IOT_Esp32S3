#define showTouchPoint 1
#define shoWPic 1

uint16_t x,y;
uint8_t z;
char touchString[25];

int UpTestCorrect_Button;
int DownTestCorrect_Button;
int UpFualtTest_Button;
int DownFualtTest_Button;
int SendData;
int lcdShowCount;

void bigbig(){
  HAL_GPIO_WritePin(buzzer_GPIO_Port, buzzer_Pin, GPIO_PIN_SET);
  osDelay(5);
  HAL_GPIO_WritePin(buzzer_GPIO_Port, buzzer_Pin, GPIO_PIN_RESET);
}

//*********************************lcd init*************************************
//******************************************************************************            
//   lcd start init for first Start
//******************************************************************************
//******************************************************************************
void lcdInit(){
  HAL_GPIO_WritePin(buzzer_GPIO_Port, buzzer_Pin, GPIO_PIN_SET);
  osDelay(150);
  HAL_GPIO_WritePin(buzzer_GPIO_Port, buzzer_Pin, GPIO_PIN_RESET);
  osDelay(150);
  HAL_GPIO_WritePin(buzzer_GPIO_Port, buzzer_Pin, GPIO_PIN_SET);
  osDelay(120);
  HAL_GPIO_WritePin(buzzer_GPIO_Port, buzzer_Pin, GPIO_PIN_RESET);
  
  Displ_Init(Displ_Orientat_270);
  if(shoWPic == 1){
    Displ_CLS(BLACK);
    drawImage(0,0,480,320,logo);
    show_uart("Show pic");
  }
  
}

//*********************************Touch Read*************************************
//******************************************************************************            
//   read touch input 
//******************************************************************************
//******************************************************************************
void ReadTouchIN(){
  Touch_GetXYtouch(&x,&y,&z);
  
  if (  x > 0 && y >0 && x < 480 && y < 320){
    if (showTouchPoint == 1 ){
      sprintf(touchString , "X:%d|Y:%d " , x ,y);
      // Displ_WChar(0, 0, 12, Font8, 1, GREEN, BLACK);
      Displ_CString(0,0, 0, 0, touchString, Font16, 1, GREEN,BLACK);
    }
    
    if(x>200 && x < 290 && y > 100 && y < 150)DownTestCorrect_Button = 1;
    if(x>390 && x < 460 && y > 100 && y < 150)UpTestCorrect_Button = 1;
    
    if(x>200 && x < 290 && y > 230 && y < 260)DownFualtTest_Button = 1;
    if(x>390 && x < 460 && y > 230 && y < 260)UpFualtTest_Button = 1;
    
    x = 0;
    y = 0;
    SendData = 1;
  }
}


//*********************************lcd print*************************************
//******************************************************************************            
//                  print in lcd
//******************************************************************************
//******************************************************************************
void lcdControl(){
  ReadTouchIN();
  ++lcdShowCount;
  if(lcdShowCount >= 5){
    lcdShowCount = 0;
    ///show correct
    sprintf(touchString , "%d " , CorrectTestCount );
    Displ_CString(330,117, 0, 0, touchString, Font16, 1, GREEN,BLACK);
    ///show fualt
    sprintf(touchString , "%d " , FaultTestCount );
    Displ_CString(330,238, 0, 0, touchString, Font16, 1, GREEN,BLACK);
    ///show NumberTestCount
    sprintf(touchString , "%d " , NumberTestCount );
    Displ_CString(75,115, 0, 0, touchString, Font16, 1, GREEN,BLACK);
    ///show TotalTestCount
    sprintf(touchString , "%d " , TotalTestCount );
    Displ_CString(75,240, 0, 0, touchString, Font16, 1, GREEN,BLACK);
    
    TotalTestCount = Main_Register[Read_TotalTestCount_Address + 1];
  }
  //*****control****
  if(DownTestCorrect_Button == 1){
    --CorrectTestCount;
    --NumberTestCount;
    osDelay(100);   
    DownTestCorrect_Button = 0;
    bigbig();
    int_register_send(CorrectTestCount,Write_CorrectTest_Address);
    int_register_send(NumberTestCount,Write_TestCount_Address);
    if(TotalTestCount >0)numberCount = TotalTestCount - NumberTestCount;
    int_register_send(numberCount,Write_numberCount_Address);
  }
  
  if(UpTestCorrect_Button == 1){
    ++CorrectTestCount;
    ++NumberTestCount;
    osDelay(100);   
    UpTestCorrect_Button = 0;
    bigbig();
    int_register_send(CorrectTestCount,Write_CorrectTest_Address);
    int_register_send(NumberTestCount,Write_TestCount_Address);
   if(TotalTestCount >0) numberCount = TotalTestCount - NumberTestCount;
    int_register_send(numberCount,Write_numberCount_Address);
  }
  
  if(DownFualtTest_Button == 1){
    --FaultTestCount;
    --NumberTestCount;
    osDelay(100);   
    DownFualtTest_Button = 0;
    bigbig();
    int_register_send(FaultTestCount,Write_FaultTest_Address);
    int_register_send(NumberTestCount,Write_TestCount_Address);
    if(TotalTestCount >0)numberCount = TotalTestCount - NumberTestCount;
    int_register_send(numberCount,Write_numberCount_Address);
  }
  
  if(UpFualtTest_Button == 1){
    ++FaultTestCount;
    ++NumberTestCount;
    osDelay(100);   
    UpFualtTest_Button = 0;
    bigbig();
    int_register_send(FaultTestCount,Write_FaultTest_Address);
    int_register_send(NumberTestCount,Write_TestCount_Address);
    
    if(TotalTestCount >0)numberCount = TotalTestCount - NumberTestCount;
    int_register_send(numberCount,Write_numberCount_Address);
  }
  
  
  
}