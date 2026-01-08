#include <LPC11xx.h>
#include "displaylib.h"

void init_lcd();
void systick_enable();
void systick_config();
void display_elapsed_time(long int ms);
void led_buttons_config();
void toggle_stopWatch();
void reset_stopWatch();

char timeString[16]; // HH:MM:SS.ss + 5 spaces
long int msElapsed = 0;

int main (void){
  systick_config();
  led_buttons_config();
  init_lcd();
  display_elapsed_time(msElapsed); // initial value

  while (1){
    // start/stop button
    if(LPC_GPIO1->DATA & 0x2){
      toggle_stopWatch();
      while(LPC_GPIO1->DATA & 0x2);
    }
    // reset button
    if(LPC_GPIO1->DATA & 0x4){
      reset_stopWatch();
      while(LPC_GPIO1->DATA & 0x4);
    }
  }

  return 0;
}

/***
  this funciton is used to initialize the LCD display
  by configure pins 0 and 1 from port 0 and pins 0 to 7 as outputs
  and then we call setup_display() which goes through the initialization sequence
  of the LCD display
***/
void init_lcd(){
  LPC_GPIO0->DIR |= 0b110;
  LPC_GPIO2->DIR |= 0xFF;
  setup_display();
}

/***
  this function is used to configure the Systick timer
  the main clock feeding the controller is set to 12MHz
  so we set the reload value register with 12MHz / 100 so that
  it reset every 10ms thus we update the time shown on the screen
***/
void systick_config(){
  SysTick->LOAD = 120000; // timer value will reset every 10ms
  SysTick->VAL = 0;
  SysTick->CTRL |= 0x6; // enable SysTick, enable interrupt, system clock
}

void display_elapsed_time(long int ms){
  long hours = ms / 3600000;// 1000*60*60
  long minutes = (ms / 60000) % 60; // 1000*60
  long seconds = (ms / 1000) % 60;
  long hundredths = (ms / 10) % 100;
  sprintf(timeString, "%02ld:%02ld:%02ld.%02ld     ", hours, minutes, seconds, hundredths);
  cursor_home();
  send_string(timeString);
}

void led_buttons_config(){
  LPC_GPIO1->DIR |= 0x0;
  LPC_GPIO3->DIR |= 0x1;
  LPC_GPIO3->DATA &= ~(1 << 0); // turn off LED initially
}

void toggle_stopWatch(){
  SysTick->CTRL ^= 0x1; // toggle enable bit
  LPC_GPIO3->DATA ^= 0x1; // toggle red LED
}

void reset_stopWatch(){
  SysTick->CTRL &= ~(0x1); // clear enable bit
  SysTick->VAL = 0; // reset Systick value
  LPC_GPIO3->DATA &= ~(1 << 0); // turn off LED
  msElapsed = 0;
  display_elapsed_time(msElapsed);
}

void SysTick_Handler(void) {
  if (msElapsed == 86400000 - 10){
    reset_stopWatch(); // reset if maximum time reached
  }
  msElapsed = (msElapsed + 10) % 86400000; // 24 hours max
  display_elapsed_time(msElapsed);
}