
#define showTouchPoint 1
uint16_t x,y;
uint8_t z;

//*********************************Touch Read*************************************
//******************************************************************************            
//   read touch input 
//******************************************************************************
//******************************************************************************
void ReadTouchIN(){
  Touch_GetXYtouch(&x,&y,&z);
  char touchString[40];
  
  if (  x > 0 && y >0 && x < 480 && y < 320){
    if (showTouchPoint == 1 ){
      sprintf(touchString , "X:%d|Y:%d " , x ,y);
      // Displ_WChar(0, 0, 12, Font8, 1, GREEN, BLACK);
      Displ_CString(0,0, 0, 0, touchString, Font16, 1, GREEN,BLACK);
    }
  }
}