#include <wiringPi.h>
#include <stdio.h>

typedef struct {
    int red; // = HIGH or LOW
    int green; // = HIGH or LOW
    int blue; // = HIGH or LOW
    const char* name;
  } Color;
  
int main()
{
    wiringPiSetup();
    struct Color;
    int ColorCounter = 0;
    int state_red = 0;
    int state_green = 0;
    int state_blue = 0;
    int i = 0;
    int merker = -1;

    Color Colortable[] = {
        {0,0,0,"Aus"},
        {0,0,1,"blau"},
        {0,1,0,"grün"},
        {0,1,1,"türkis"},
        {1,0,0,"rot"},
        {1,0,1,"pink"},
        {1,1,0,"gelb"},
        {1,1,1,"weiß"}
    };

    const int r_led_pin = 0; // WiringPi pin 17 equals pin 11 on the GPIO header
    const int g_led_pin = 2; // WiringPi pin 27 equals pin 13 on the GPIO header
    const int b_led_pin = 3; // WiringPi pin 22 equals pin 15 on the GPIO header

    pinMode(r_led_pin, INPUT); // Set pin as input
    pinMode(g_led_pin, INPUT); // Set pin as input
    pinMode(b_led_pin, INPUT); // Set pin as input

    do// 8 Varianten durchgehen
    {
        state_red = digitalRead(r_led_pin);
        state_green = digitalRead(g_led_pin);
        state_blue = digitalRead(b_led_pin);
        i = 4*state_red + 2*state_green + 1*state_blue;
        if(i != merker)
        {
            printf("Farbe: %s\n", Colortable[i].name);
            ColorCounter++;
            merker = i;
        }

        delay(100); // Wait 100 ms
    }while(ColorCounter < 8);

    printf("Programm beendet!");
    return 0;
}