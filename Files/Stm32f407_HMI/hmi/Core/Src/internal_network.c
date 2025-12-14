//                  internal network
#include "crc.c"
#define RS_485_CDE2_Port   GPIOA
#define RS_485_CDE2_Pin    GPIO_PIN_8


#define device_id                           0x00

uint8_t timer_end_packet_recive;

//ME//
uint8_t Main_Register[2000] , Main_Register_last ,fault_packet;
//ME//

struct
{
uint8_t data[250];
uint16_t data_lenght;
uint8_t busy;	
uint16_t number;	
uint8_t response;	
}internal_network_send;

struct
{
uint8_t data[250];	
uint16_t data_lenght;
uint16_t number;	
uint8_t recive_complate;
uint8_t response;		
}internal_network_recive;
//-------------------- inttrupts usart -----------------
void USART1_IRQHandler(void)
{
//LED_6_GPIO_Port ->ODR |=LED_6_Pin;
	HAL_UART_IRQHandler(&huart1);
	if(__HAL_UART_GET_FLAG(&huart1,UART_FLAG_TC)!=RESET)  //data send complate
	{
		
		__HAL_UART_CLEAR_FLAG(&huart1,UART_FLAG_TC);
		HAL_GPIO_WritePin(RS_485_CDE2_Port, RS_485_CDE2_Pin, GPIO_PIN_RESET);
	}  
	
	if(__HAL_UART_GET_FLAG(&huart1,UART_FLAG_RXNE)!=RESET) //data recive
	{		
//      HAL_TIM_Base_Start_IT(&htim6);
		__HAL_UART_CLEAR_FLAG(&huart1,UART_FLAG_RXNE);
	
            if(internal_network_recive.recive_complate==1)
						{
							internal_network_recive.recive_complate=0;
							internal_network_recive.number=0 ;	
			    	}		
            internal_network_recive.data[internal_network_recive.number]=(USART1->DR & (uint16_t)0x01FF);            
	          internal_network_recive.number++;	
//						TIM6->CNT=0;
                                                timer_end_packet_recive=0;
	}  	
		  
//LED_6_GPIO_Port ->ODR &=~LED_6_Pin;
}
//------------------------------------------------------

//------------------- internal_network config ----------
void internal_network_config(void)
{
HAL_UART_IRQHandler(&huart1);	
__HAL_UART_ENABLE_IT(&huart1, UART_IT_RXNE);
__HAL_UART_ENABLE_IT(&huart1, UART_IT_TC);
//  __HAL_UART_ENABLE_IT(&huart2, UART_IT_ERR);		
Main_Register[device_id]=0x01;
}
////----------------------Write register------------------------------------------
//void  internal_network_Write_Registers(uint8_t address,uint16_t Starting_Register,uint16_t Quantity,const uint8_t *data)
//{
//uint8_t i, crc[2];	
//uint8_t Number_of_Data_Bytes;	
//Number_of_Data_Bytes=((uint8_t)Quantity);	
//internal_network_send.response=0;	
//internal_network_send.data[0]=address;	
//internal_network_send.data[1]=0x06;	
//internal_network_send.data[2]=(Starting_Register>>8);		
//internal_network_send.data[3]=(uint8_t)Starting_Register;	
//internal_network_send.data[4]=(Quantity>>8);		
//internal_network_send.data[5]=(uint8_t)Quantity;	
//internal_network_send.data[6]=Number_of_Data_Bytes;
//for(i=0;i<Number_of_Data_Bytes;i++)internal_network_send.data[7+i]=data[i];
//getMBCRC(internal_network_send.data,(Number_of_Data_Bytes+7),crc);
//internal_network_send.data[7+Number_of_Data_Bytes]=crc[1];	
//internal_network_send.data[8+Number_of_Data_Bytes]=crc[0];	
//internal_network_send.data_lenght=(9+Number_of_Data_Bytes);
////-------------------------------------------------		
//HAL_GPIO_WritePin(RS_485_CDE2_Port, RS_485_CDE2_Pin, GPIO_PIN_SET);		 
//if(HAL_UART_Transmit_IT(&huart2,internal_network_send.data,internal_network_send.data_lenght)==HAL_OK)return;
//HAL_GPIO_WritePin(RS_485_CDE2_Port,RS_485_CDE2_Pin , GPIO_PIN_RESET);	
//}
////----------------------Write multi register------------------------------------------
//void  internal_network_Write_multi_Registers(uint8_t address,uint16_t Starting_Register,uint16_t Quantity,const uint8_t *data)
//{
//uint8_t i, crc[2];	
//uint8_t Number_of_Data_Bytes;	
//Number_of_Data_Bytes=((uint8_t)Quantity);
//internal_network_send.response=0;			
//internal_network_send.data[0]=address;	
//internal_network_send.data[1]=0x10;	
//internal_network_send.data[2]=(Starting_Register>>8);		
//internal_network_send.data[3]=(uint8_t)Starting_Register;	
//internal_network_send.data[4]=(Quantity>>8);		
//internal_network_send.data[5]=(uint8_t)Quantity;	
//internal_network_send.data[6]=Number_of_Data_Bytes;
//for(i=0;i<Number_of_Data_Bytes;i++)internal_network_send.data[7+i]=data[i];
//getMBCRC(internal_network_send.data,(Number_of_Data_Bytes+7),crc);
//internal_network_send.data[7+Number_of_Data_Bytes]=crc[1];	
//internal_network_send.data[8+Number_of_Data_Bytes]=crc[0];	
//internal_network_send.data_lenght=(9+Number_of_Data_Bytes);
////-------------------------------------------------		
//HAL_GPIO_WritePin(RS_485_CDE2_Port, RS_485_CDE2_Pin, GPIO_PIN_SET);		 
//if(HAL_UART_Transmit_IT(&huart2,internal_network_send.data,internal_network_send.data_lenght)==HAL_OK)return;
//HAL_GPIO_WritePin(RS_485_CDE2_Port,RS_485_CDE2_Pin , GPIO_PIN_RESET);	
//}

//-------------------- Write registar response ----------
void  internal_network_Write_Registers_response(uint16_t Starting_Register,uint16_t Quantity)
{
uint8_t  crc[2];	
	
internal_network_send.data[0]=Main_Register[device_id];
internal_network_send.data[1]=0x06;	
internal_network_send.data[2]=(Starting_Register>>8);		
internal_network_send.data[3]=(uint8_t)Starting_Register;	
internal_network_send.data[4]=(Quantity>>8);		
internal_network_send.data[5]=(uint8_t)Quantity;	
getMBCRC(internal_network_send.data,(6),crc);
internal_network_send.data[6]=crc[1];	
internal_network_send.data[7]=crc[0];	
internal_network_send.data_lenght=(8);
//-------------------------------------------------	
HAL_GPIO_WritePin(RS_485_CDE2_Port, RS_485_CDE2_Pin, GPIO_PIN_SET);		 
if(HAL_UART_Transmit_IT(&huart1,internal_network_send.data,internal_network_send.data_lenght)==HAL_OK)return;
HAL_GPIO_WritePin(RS_485_CDE2_Port,RS_485_CDE2_Pin , GPIO_PIN_RESET);	
}

//-------------------- Write multi registar response ----------
void  internal_network_Write_multi_Registers_response(uint16_t Starting_Register,uint16_t Quantity)
{
uint8_t crc[2];	
	
internal_network_send.data[0]=Main_Register[device_id];
internal_network_send.data[1]=0x10;	
internal_network_send.data[2]=(Starting_Register>>8);		
internal_network_send.data[3]=(uint8_t)Starting_Register;	
internal_network_send.data[4]=(Quantity>>8);		
internal_network_send.data[5]=(uint8_t)Quantity;	
getMBCRC(internal_network_send.data,(6),crc);
internal_network_send.data[6]=crc[1];	
internal_network_send.data[7]=crc[0];	
internal_network_send.data_lenght=(8);
//-------------------------------------------------		
HAL_GPIO_WritePin(RS_485_CDE2_Port, RS_485_CDE2_Pin, GPIO_PIN_SET);		 
if(HAL_UART_Transmit_IT(&huart1,internal_network_send.data,internal_network_send.data_lenght)==HAL_OK)return;
HAL_GPIO_WritePin(RS_485_CDE2_Port,RS_485_CDE2_Pin , GPIO_PIN_RESET);			
}
////-------------------- Read register---------------------
//void internal_network_Read_Registers(uint8_t address,uint16_t Starting_Register,uint16_t Quantity)
//{
//uint8_t	crc[2];		
//internal_network_send.response=0;		
//internal_network_send.data[0]=address;	
//internal_network_send.data[1]=0x03;	
//internal_network_send.data[2]=(Starting_Register>>8);		
//internal_network_send.data[3]=(uint8_t)Starting_Register;	
//internal_network_send.data[4]=(Quantity>>8);		
//internal_network_send.data[5]=(uint8_t)Quantity;	
//getMBCRC(internal_network_send.data,6,crc);
//internal_network_send.data[6]=crc[1];	
//internal_network_send.data[7]=crc[0];	
//internal_network_send.data_lenght=8;
////-------------------------------------------------		
//HAL_GPIO_WritePin(RS_485_CDE2_Port, RS_485_CDE2_Pin, GPIO_PIN_SET);		 
//if(HAL_UART_Transmit_IT(&huart2,internal_network_send.data,internal_network_send.data_lenght)==HAL_OK)return;
//HAL_GPIO_WritePin(RS_485_CDE2_Port,RS_485_CDE2_Pin , GPIO_PIN_RESET);	
//}
//-------------------- response read register -----------
void  internal_network_Read_Registers_response(uint16_t Starting_Register,uint16_t Quantity)
{	
uint8_t i=0,crc[2];	
internal_network_send.data[0]=Main_Register[device_id];	
internal_network_send.data[1]=0x03;			
internal_network_send.data[2]=(uint8_t)Quantity;	
for(i=0;i<((uint8_t)Quantity);i++)internal_network_send.data[3+i]=Main_Register[Starting_Register+i];
getMBCRC(internal_network_send.data,(Quantity+3),crc);
internal_network_send.data[Quantity+3]=crc[1];	
internal_network_send.data[Quantity+4]=crc[0];	
internal_network_send.data_lenght=(5+Quantity);
//-------------------------------------------------		
HAL_GPIO_WritePin(RS_485_CDE2_Port, RS_485_CDE2_Pin, GPIO_PIN_SET);		 
if(HAL_UART_Transmit_IT(&huart1,internal_network_send.data,internal_network_send.data_lenght)==HAL_OK)return;
HAL_GPIO_WritePin(RS_485_CDE2_Port,RS_485_CDE2_Pin , GPIO_PIN_RESET);		
}

//-------------------- response read single register -----------
void  internal_network_Read_single_Registers_response(uint16_t Starting_Register,uint16_t Quantity)
{
uint8_t i, crc[2];	
	
internal_network_send.data[0]=Main_Register[device_id];	
internal_network_send.data[1]=0x04;			
internal_network_send.data[2]=(uint8_t)Quantity;	
for(i=0;i<((uint8_t)Quantity);i++)internal_network_send.data[3+i]=Main_Register[Starting_Register+i];
getMBCRC(internal_network_send.data,(Quantity+3),crc);
internal_network_send.data[Quantity+3]=crc[1];	
internal_network_send.data[Quantity+4]=crc[0];	
internal_network_send.data_lenght=(5+Quantity);
//-------------------------------------------------		
HAL_GPIO_WritePin(RS_485_CDE2_Port, RS_485_CDE2_Pin, GPIO_PIN_SET);		 
if(HAL_UART_Transmit_IT(&huart1,internal_network_send.data,internal_network_send.data_lenght)==HAL_OK)return;
HAL_GPIO_WritePin(RS_485_CDE2_Port,RS_485_CDE2_Pin , GPIO_PIN_RESET);		
}

/*
//------------------- inttrupt delay -------------------
void TIM6_DAC_IRQHandler(void)
{
uint8_t crc[2];
uint8_t i=0;	
uint16_t starting_register,Quantity;

HAL_DAC_IRQHandler(&hdac);
HAL_TIM_IRQHandler(&htim6);
  
HAL_TIM_Base_Stop_IT(&htim6);
internal_network_recive.recive_complate=1;	
//	__HAL_UART_DISABLE_IT(&huart2, UART_IT_RXNE);
//----------------------- check for crc ------------------------------------	
getMBCRC(internal_network_recive.data,internal_network_recive.number-2,crc);	
if(internal_network_recive.data[internal_network_recive.number-2]!=crc[1] || internal_network_recive.data[internal_network_recive.number-1]!=crc[0])return;
//--------------------------------------------------------------------------

//--------------------------response to request ----------------------------	
if(	internal_network_recive.data[0]==Main_Register[device_id])
{	
starting_register=internal_network_recive.data[2];
starting_register<<=8;
starting_register+=	internal_network_recive.data[3];	
	
	Quantity=internal_network_recive.data[4];
	Quantity<<=8;
	Quantity+=	internal_network_recive.data[5];
	
//-------------------------------	read multi register
if(	internal_network_recive.data[1]==0x03)	{
internal_network_Read_Registers_response(starting_register,	(Quantity*2));	
}
//-------------------------------

//-------------------------------	read register
if(	internal_network_recive.data[1]==0x04)	{
internal_network_Read_single_Registers_response(starting_register,	(Quantity*2));	
}
//-------------------------------


//-------------------------------Write register
if(	internal_network_recive.data[1]==0x06)	{
	
		Main_Register[starting_register]=internal_network_recive.data[4];
	if(starting_register<256)EEPROM_WRIGHT(starting_register,Main_Register[starting_register]);
    Main_Register[starting_register+1]=internal_network_recive.data[5];
	if(starting_register+1<256)EEPROM_WRIGHT(starting_register+1,Main_Register[starting_register+1]);
	Quantity=2;
//-------------------------------------------------------------------------------
	

internal_network_Write_Registers_response(starting_register,	(Quantity*2));;	
}	
//-------------------------------	

//-------------------------------Write multi register
if(	internal_network_recive.data[1]==0x10)	{

Quantity=	internal_network_recive.data[6];
	
for(i=0;i<Quantity;i++){	
		Main_Register[starting_register+i]=internal_network_recive.data[7+i];
	  if(starting_register+i<256)EEPROM_WRIGHT(starting_register+i,Main_Register[starting_register+i]);
}	


internal_network_Write_multi_Registers_response(starting_register,	(Quantity*2));;	
}	
//-------------------------------	
//__HAL_UART_ENABLE_IT(&huart2, UART_IT_RXNE);
return;
}


//--------------------------------------------------------------------------
internal_network_send.response=1;	    //recive packet request complate
}
*/




//-------------------------------------------------------------------------
void network(void){
uint8_t crc[2];
uint8_t i=0;	
uint16_t starting_register,Quantity; 

//##############################################################################
//net rs485
//#############################################################################
  if(internal_network_recive.recive_complate==0 ){
    timer_end_packet_recive++;
    if(timer_end_packet_recive>2) {
      
internal_network_recive.recive_complate=1;	
//	__HAL_UART_DISABLE_IT(&huart2, UART_IT_RXNE);
//----------------------- check for crc ------------------------------------	
getMBCRC(internal_network_recive.data,internal_network_recive.number-2,crc);	
if(internal_network_recive.data[internal_network_recive.number-2]!=crc[1] || internal_network_recive.data[internal_network_recive.number-1]!=crc[0])return;
//--------------------------------------------------------------------------

//--------------------------response to request ----------------------------	
if(	internal_network_recive.data[0]==Main_Register[device_id])
{	
starting_register=internal_network_recive.data[2];
starting_register<<=8;
starting_register+=	internal_network_recive.data[3];	
	
	Quantity=internal_network_recive.data[4];
	Quantity<<=8;
	Quantity+=	internal_network_recive.data[5];
	
//-------------------------------	read multi register
if(	internal_network_recive.data[1]==0x03)	{
internal_network_Read_Registers_response(starting_register,	(Quantity*2));	
}
//-------------------------------

//-------------------------------	read register
if(	internal_network_recive.data[1]==0x04)	{
internal_network_Read_single_Registers_response(starting_register,	(Quantity*2));	
}
//-------------------------------


//-------------------------------Write register
if(	internal_network_recive.data[1]==0x06)	{
	
		Main_Register[starting_register]=internal_network_recive.data[4];
	//if(starting_register<256)EEPROM_WRIGHT(starting_register,Main_Register[starting_register]);
    Main_Register[starting_register+1]=internal_network_recive.data[5];
	//if(starting_register+1<256)EEPROM_WRIGHT(starting_register+1,Main_Register[starting_register+1]);
	Quantity=2;
//******************************************************************************
	

internal_network_Write_Registers_response(starting_register,	(Quantity*2));;	
}	
//-------------------------------	

//-------------------------------Write multi register
if(	internal_network_recive.data[1]==0x10)	{

Quantity=	internal_network_recive.data[6];
	
for(i=0;i<Quantity;i++){	
		Main_Register[starting_register+i]=internal_network_recive.data[7+i];
	//  if(starting_register+i<256)EEPROM_WRIGHT(starting_register+i,Main_Register[starting_register+i]);
}	


internal_network_Write_multi_Registers_response(starting_register,	(Quantity*2));;	
}	
//-------------------------------	
//__HAL_UART_ENABLE_IT(&huart2, UART_IT_RXNE);      
}
internal_network_send.response=1;	    //recive packet request complate
      
      
    }  
  }
//##############################################################################

}


//#################################################
void send_net_float(float f,uint16_t address){
  Main_Register[address+0]=MAKE_8_FLOAT(f,1);
  Main_Register[address+1]=MAKE_8_FLOAT(f,0);
  Main_Register[address+2]=MAKE_8_FLOAT(f,3);
  Main_Register[address+3]=MAKE_8_FLOAT(f,2);		
}

void int_register_send(int f,uint16_t address){
  Main_Register[address+1]=(uint8_t)f;
  f>>=8;
  Main_Register[address]=(uint8_t)f;	
}


unsigned int get_register(uint16_t address){
  return Main_Register[address+1]  + Main_Register[address]*256;
  
}

void float_register_send(float f,uint16_t address){
  Main_Register[address+0]=MAKE_8_FLOAT(f,1);
  Main_Register[address+1]=MAKE_8_FLOAT(f,0);
  Main_Register[address+2]=MAKE_8_FLOAT(f,3);
  Main_Register[address+3]=MAKE_8_FLOAT(f,2);
}





	
	


