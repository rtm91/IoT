#include <wiringPi.h>
int main()
{
    wiringPiSetup();
    const int led_pin = 1; // WiringPi pin 1 equals pin 18 on the GPIO header
    pinMode(led_pin, OUTPUT); // Set pin as output
    for (int i = 0; i < 5; ++i) // Blink 5 times
    {
        digitalWrite(led_pin, HIGH); // Set pin high (output voltage 3.3V)
        delay(500); // Wait 500 ms
        digitalWrite(led_pin, LOW); // Set pin low (output voltage 0.0V)
        delay(500); // Wait 500 ms
    }
    pinMode(led_pin, INPUT); // Reset pin as input
    return 0;
}
