

struct {
  uint8_t data[250];
  uint16_t data_lenght;
  uint8_t busy;
  uint16_t number;
  uint8_t response;
} internal_network_send;

struct {
  uint8_t data[250];
  uint16_t data_lenght;
  uint16_t number;
  uint8_t recive_complate;
  uint8_t response;
} internal_network_recive;

unsigned long last_rx_time = 0;

uint8_t MAKE_8_FLOAT(float var, uint8_t offset) {
  union {
    uint8_t b[4];
    float f;
  } data;
  data.f = var;


  return data.b[offset];
}

// ---------------- CRC (همان تابعی که فرستادی) ----------------
#ifndef __CRC__
#define __CRC__

void getMBCRC(uint8_t *buf, int bufLen, uint8_t *crc) {  // Function name and parameter list returning a void
  // *buf pointer to character array used to calculate CRC
  // bufLen number of characters to calculate CRC for
  // *crc pointer to the array that contains the calculated CRC
  unsigned long crc_0 = 0xffff;                      // Declare and initialize variables
  unsigned long crc_1 = 0x0000;                      // Declare and initialize variables
  int i, j;                                          // Declare and initialize variables
  for (i = 0; i < bufLen; i++) {                     // Loop through characters of input array
    crc_0 ^= ((unsigned long)buf[i] & 0x00ff);       // XOR current character with 0x00ff
    for (j = 0; j < 8; j++) {                        // Loop through characters bits
      crc_1 = (crc_0 >> 1) & 0x7fff;                 // shift result right one place and store
      if (crc_0 & 0x0001)                            // if pre-shifted value bit 0 is set
        crc_0 = (crc_1 ^ 0xa001);                    // XOR the shifted value with 0xa001
      else                                           // if pre-shifted value bit 0 is not set
        crc_0 = crc_1;                               // set the pre-shifted value equal to the shifted value
    }                                                // End for loop - Loop through characters bits
  }                                                  // End for loop - Loop through characters of input array
  crc[0] = (unsigned char)((crc_0 / 256) & 0x00ff);  // Hi byte
  crc[1] = (unsigned char)(crc_0 & 0x00ff);          // Lo byte
  return;                                            // Return to calling function
}

#endif
// -------------------------------------------------------------

// ---------- ماکروی تبدیل float به بایت (شبیه کد شما) ----------
#define MAKE_8_FLOAT(f, idx) (((uint8_t *)&(f))[idx])

// ---------- توابع کمکی رجیستر ----------
void send_net_float(float f, uint16_t address) {
  // همان ترتیب بایت در کد STM32: [1,0,3,2]
  Main_Register[address + 0] = MAKE_8_FLOAT(f, 1);
  Main_Register[address + 1] = MAKE_8_FLOAT(f, 0);
  Main_Register[address + 2] = MAKE_8_FLOAT(f, 3);
  Main_Register[address + 3] = MAKE_8_FLOAT(f, 2);
}

void int_register_send(int f, uint16_t address) {
  Main_Register[address + 1] = (uint8_t)f;
  f >>= 8;
  Main_Register[address] = (uint8_t)f;
}

unsigned int get_register(uint16_t address) {
  return (unsigned int)Main_Register[address + 1] + ((unsigned int)Main_Register[address] << 8);
}

void float_register_send(float f, uint16_t address) {
  Main_Register[address + 0] = MAKE_8_FLOAT(f, 1);
  Main_Register[address + 1] = MAKE_8_FLOAT(f, 0);
  Main_Register[address + 2] = MAKE_8_FLOAT(f, 3);
  Main_Register[address + 3] = MAKE_8_FLOAT(f, 2);
}

// ---------- ارسال با کنترل DE ----------
void rs485Transmit(const uint8_t *buf, uint16_t len) {
  // Set DE = HIGH => ارسال
  digitalWrite(RS485_DE_PIN, HIGH);
  // ارسال داده
  Serial1.write(buf, len);
  // منتظر بمون تا همهٔ داده‌ها فرستاده شوند
  Serial1.flush();  // تا زمانی که بافر ارسال خالی شود
  // کمی تاخیر کوچک برای اطمینان از فروختن آخرین بیت (معمولاً flush کافی است)
  delayMicroseconds(100);
  // Set DE = LOW => دریافت
  digitalWrite(RS485_DE_PIN, LOW);
}

// ---------- پاسخ‌ها (همان نام‌ها و منطق نسخهٔ STM32) ----------
void internal_network_Write_Registers_response(uint16_t Starting_Register, uint16_t Quantity) {
  uint8_t crc[2];
  internal_network_send.data[0] = Main_Register[device_id];
  internal_network_send.data[1] = 0x06;
  internal_network_send.data[2] = (Starting_Register >> 8) & 0xFF;
  internal_network_send.data[3] = (uint8_t)Starting_Register;
  internal_network_send.data[4] = (Quantity >> 8) & 0xFF;
  internal_network_send.data[5] = (uint8_t)Quantity;
  getMBCRC(internal_network_send.data, 6, crc);
  // در کد STM32 شما crc[1] سپس crc[0] به پیام اضافه می‌شود
  internal_network_send.data[6] = crc[1];
  internal_network_send.data[7] = crc[0];
  internal_network_send.data_lenght = 8;
  rs485Transmit(internal_network_send.data, internal_network_send.data_lenght);
}

void internal_network_Write_multi_Registers_response(uint16_t Starting_Register, uint16_t Quantity) {
  uint8_t crc[2];
  internal_network_send.data[0] = Main_Register[device_id];
  internal_network_send.data[1] = 0x10;
  internal_network_send.data[2] = (Starting_Register >> 8) & 0xFF;
  internal_network_send.data[3] = (uint8_t)Starting_Register;
  internal_network_send.data[4] = (Quantity >> 8) & 0xFF;
  internal_network_send.data[5] = (uint8_t)Quantity;
  getMBCRC(internal_network_send.data, 6, crc);
  internal_network_send.data[6] = crc[1];
  internal_network_send.data[7] = crc[0];
  internal_network_send.data_lenght = 8;
  rs485Transmit(internal_network_send.data, internal_network_send.data_lenght);
}

void internal_network_Read_Registers_response(uint16_t Starting_Register, uint16_t Quantity) {
  uint8_t i = 0, crc[2];
  internal_network_send.data[0] = Main_Register[device_id];
  internal_network_send.data[1] = 0x03;
  internal_network_send.data[2] = (uint8_t)Quantity;
  for (i = 0; i < ((uint8_t)Quantity); i++) {
    internal_network_send.data[3 + i] = Main_Register[Starting_Register + i];
  }
  getMBCRC(internal_network_send.data, (Quantity + 3), crc);
  internal_network_send.data[Quantity + 3] = crc[1];
  internal_network_send.data[Quantity + 4] = crc[0];
  internal_network_send.data_lenght = (5 + Quantity);
  rs485Transmit(internal_network_send.data, internal_network_send.data_lenght);
}

void internal_network_Read_single_Registers_response(uint16_t Starting_Register, uint16_t Quantity) {
  uint8_t i, crc[2];
  internal_network_send.data[0] = Main_Register[device_id];
  internal_network_send.data[1] = 0x04;
  internal_network_send.data[2] = (uint8_t)Quantity;
  for (i = 0; i < ((uint8_t)Quantity); i++)
    internal_network_send.data[3 + i] = Main_Register[Starting_Register + i];
  getMBCRC(internal_network_send.data, (Quantity + 3), crc);
  internal_network_send.data[Quantity + 3] = crc[1];
  internal_network_send.data[Quantity + 4] = crc[0];
  internal_network_send.data_lenght = (5 + Quantity);
  rs485Transmit(internal_network_send.data, internal_network_send.data_lenght);
}

// ---------- network() همان منطق STM32 ----------
void network(void) {
  // خواندن بایت‌های دریافتی و پر کردن بافر مشابه ISR در STM32
  while (Serial1.available()) {
    int b = Serial1.read();
    if (b >= 0) {
      internal_network_recive.data[internal_network_recive.number] = (uint8_t)b;
      internal_network_recive.number++;
      last_rx_time = millis();

      // محافظت در برابر سرریز
      if (internal_network_recive.number >= sizeof(internal_network_recive.data)) {
        internal_network_recive.number = 0;  // ریست در صورت overflow
      }
    }
  }

  uint8_t crc[2];
  uint8_t i = 0;
  uint16_t starting_register, Quantity;

  if (internal_network_recive.recive_complate == 0) {
    if (internal_network_recive.number > 0) {
      if ((millis() - last_rx_time) > PACKET_TIMEOUT_MS) {
        // پایان بسته
        internal_network_recive.recive_complate = 1;

        // حداقل دو بایت CRC لازم است
        if (internal_network_recive.number < 2) {
          internal_network_recive.number = 0;
          internal_network_recive.recive_complate = 0;
          return;
        }

        // بررسی CRC
        getMBCRC(internal_network_recive.data, internal_network_recive.number - 2, crc);
        if (internal_network_recive.data[internal_network_recive.number - 2] != crc[1] || internal_network_recive.data[internal_network_recive.number - 1] != crc[0]) {
          // CRC غلط => رد
          internal_network_recive.number = 0;
          internal_network_recive.recive_complate = 0;
          return;
        }

        // پاسخ به درخواست
        if (internal_network_recive.data[0] == Main_Register[device_id]) {
          starting_register = internal_network_recive.data[2];
          starting_register <<= 8;
          starting_register += internal_network_recive.data[3];

          Quantity = internal_network_recive.data[4];
          Quantity <<= 8;
          Quantity += internal_network_recive.data[5];

          // read multi register (0x03)
          if (internal_network_recive.data[1] == 0x03) {
            internal_network_Read_Registers_response(starting_register, (Quantity * 2));
          }

          // read single/input register (0x04)
          if (internal_network_recive.data[1] == 0x04) {
            internal_network_Read_single_Registers_response(starting_register, (Quantity * 2));
          }

          // write single register (0x06)
          if (internal_network_recive.data[1] == 0x06) {
            Main_Register[starting_register] = internal_network_recive.data[4];
            Main_Register[starting_register + 1] = internal_network_recive.data[5];
            Quantity = 2;
            internal_network_Write_Registers_response(starting_register, (Quantity * 2));
          }

          // write multiple registers (0x10)
          if (internal_network_recive.data[1] == 0x10) {
            Quantity = internal_network_recive.data[6];
            for (i = 0; i < Quantity; i++) {
              Main_Register[starting_register + i] = internal_network_recive.data[7 + i];
            }
            internal_network_Write_multi_Registers_response(starting_register, (Quantity * 2));
          }
        }

        internal_network_send.response = 1;  // مشابه نسخهٔ STM32

        // پاک کردن بافر جهت بستهٔ بعدی
        internal_network_recive.number = 0;
        internal_network_recive.recive_complate = 0;
      }
    }
  }

}


// ---------- پیکربندی اولیه ----------
void internal_network_config(void) {
  Main_Register[device_id] = 0x01;
  internal_network_recive.number = 0;
  internal_network_recive.recive_complate = 0;
  internal_network_recive.response = 0;
  internal_network_recive.data_lenght = 0;
  internal_network_send.number = 0;
  internal_network_send.response = 0;
  internal_network_send.busy = 0;
  internal_network_send.data_lenght = 0;
}