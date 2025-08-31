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

    const int r_led_pin = 4; // WiringPi pin 4 equals pin 23 on the GPIO header
    const int g_led_pin = 5; // WiringPi pin 5 equals pin 24 on the GPIO header
    const int b_led_pin = 6; // WiringPi pin 6 equals pin 25 on the GPIO header

    pinMode(r_led_pin, OUTPUT); // Set pin as output
    pinMode(g_led_pin, OUTPUT); // Set pin as output
    pinMode(b_led_pin, OUTPUT); // Set pin as output

    for (int i = 0; i < 8; ++i) // 8 Varianten durchgehen
    {
        digitalWrite(r_led_pin, Colortable[i].red); // Set pin high (output voltage 3.3V)
        digitalWrite(g_led_pin, Colortable[i].green); // Set pin high (output voltage 3.3V)
        digitalWrite(b_led_pin, Colortable[i].blue); // Set pin high (output voltage 3.3V)

        printf("Farbe: %s\n", Colortable[i].name);
        delay(2000); // Wait 2000 ms
    }

    pinMode(r_led_pin, INPUT); // Reset pin as input
    pinMode(g_led_pin, INPUT); // Reset pin as input
    pinMode(b_led_pin, INPUT); // Reset pin as input

    return 0;
}