
#define LCDCMD LPC_GPIO0->DATA
#define LCDDATA LPC_GPIO2->DATA

#define LCD_RS 0b100
#define LCD_E 0b10

void delay_us(int count);
void send_cmd(unsigned char cmd);
void send_char(unsigned char letter);
void send_string(char *string);
void clear_screen();
void cursor_home();
void cursor_second_line();
void setup_display();
