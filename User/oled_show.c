#include "oled.h"
#include "pwd.h"
#include "stdbool.h"
#include "string.h"

extern int set_temp;
extern int cur_temp;

uint8_t get_volume15(){// volume range (0..15)
    return 10;
}


// 整数转字符串（支持负数）
void int_to_str(int num, char *str) {
    int i = 0;
    int is_negative = 0;

    // 处理负数
    if (num < 0) {
        is_negative = 1;
        num = -num;
    }

    // 处理0的特殊情况
    if (num == 0) {
        str[i++] = '0';
        str[i] = '\0';
        return;
    }

    // 逐位提取数字（逆序）
    while (num > 0) {
        str[i++] = (num % 10) + '0';
        num /= 10;
    }

    // 添加负号
    if (is_negative) {
        str[i++] = '-';
    }

    // 反转字符串（因为上面是逆序存储的）
    str[i] = '\0';
    int len = strlen(str);
    for (int j = 0; j < len / 2; j++) {
        char temp = str[j];
        str[j] = str[len - j - 1];
        str[len - j - 1] = temp;
    }
}

char int_buffer[16] = {0};

void OLED_print_int(int num){
  for(int i=0; i< 10; i++) int_buffer[i] = 0;
  int_to_str(num, int_buffer);
  OLED_print(int_buffer);
}


// ===================================================================================
// OLED Symbols
// ===================================================================================
const uint8_t BAT_OK[] = {
  0x7C, 0x04, 0x07, 0x01, 0x07, 0x84, 0xDC, 0x73, 0x46, 0x4C, 0x46, 0x43, 0x41, 0x7C
};

const uint8_t BAT_WEAK[] = {
  0x34, 0x64, 0xC7, 0x81, 0xC7, 0x64, 0x34, 0x58, 0x4C, 0x46, 0x43, 0x46, 0x4C, 0x58
};

const uint8_t ANT_BIG[] = {
  0x03, 0x0C, 0x30, 0xFF, 0x30, 0x0C, 0x03, 0x00, 0x00, 0x00, 0x7F, 0x00, 0x00, 0x00
};

const uint8_t ANT[] = {
  0x01, 0x02, 0x04, 0x7F, 0x04, 0x02, 0x01
};

// ===================================================================================
// OLED Update Function
// ===================================================================================
void OLED_update(void) {
  OLED_clear();
  OLED_cursor(0, 0); OLED_textsize(OLED_SMOOTH); OLED_print("Set:");
  OLED_cursor(50, 0); OLED_textsize(OLED_SMOOTH); OLED_print_int(set_temp);
  // OLED_drawBitmap(121, 0, 7, 16, BAT_OK);

  OLED_cursor(10, 20); OLED_printSegment(cur_temp*100, 5, 1, 2);

  if(Output_Status()){
    OLED_cursor(100, 2); OLED_print("On");
  }else{
    OLED_cursor(94, 2); OLED_print("Off");
  }

  OLED_cursor(0, 56); OLED_textsize(1); OLED_print("Volume:");
  OLED_drawRect(50, 56, 78, 7, 1);
  uint8_t xpos = 47;
  uint8_t vol  = get_volume15();
  while(vol--) OLED_fillRect(xpos+=5, 58, 4, 3, 1);

  OLED_refresh();
}