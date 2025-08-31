#include <wiringPi.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <lcd.h>
#include <mcp3004.h>
#include <mcp4802.h>

#define MCP3004_BASE 100
#define MCP4802_BASE 120
#define SPI_CHAN_0 0
#define SPI_CHAN_1 1

//LCD-PINS
#define LCD_RS  27
#define LCD_E   29
#define LCD_D4  22
#define LCD_D5  1
#define LCD_D6  24
#define LCD_D7  25
#define MINNIVEAU 50

double readvoltage(int channel);
double convertToVoltage(int channel);
double calcRntcFromVoltage(double Untc);
double calcHeightFromVoltage(double Uheight);
double calcTemperatureNTC(double R);
double kelvinToCelsius(double kelvin);

int main(void)
{
    wiringPiSetup();
    mcp3004Setup(MCP3004_BASE, SPI_CHAN_0);
    mcp4802Setup(MCP4802_BASE, SPI_CHAN_1);

    const int motor_pin = 3;    // WiringPi pin 5 equals pin 22 on the GPIO header
    const int ledred_pin = 4;   // WiringPi pin 4 equals pin 23 on the GPIO header
    const int ledgreen_pin = 5; // WiringPi pin 5 equals pin 24 on the GPIO header
    int lcd;

    pinMode(ledred_pin, OUTPUT); 
    pinMode(ledgreen_pin, OUTPUT); 
    pinMode(motor_pin, OUTPUT);
    
    analogWrite(MCP4802_BASE, 255);
    digitalWrite(motor_pin, LOW);
    // digitalWrite(motor_pin, HIGH); // Set pin high (output voltage 3.3V)

    lcd = lcdInit(2, 16, 4, LCD_RS, LCD_E, LCD_D4, LCD_D5, LCD_D6, LCD_D7, 0, 0, 0, 0);
    if (lcd == -1) {
        printf("LCD initialisierung fehlgeschlagen\n");
        return 1;
    }
    
    lcdPosition(lcd, 0, 0); // Spalte 0, Zeile 0
    lcdPuts(lcd, "Initialisierung!");

    for (int i = 0; i < 3; ++i) // Blink 5 times
    {
        digitalWrite(ledred_pin, HIGH); // Set pin high (output voltage 3.3V)
        digitalWrite(ledgreen_pin, HIGH); // Set pin high (output voltage 3.3V)
        delay(500); // Wait 500 ms
        digitalWrite(ledred_pin, LOW); // Set pin low (output voltage 0.0V)
        digitalWrite(ledgreen_pin, LOW); // Set pin low (output voltage 0.0V)
        delay(500); // Wait 500 ms
    }

    FILE *output = fopen(".//OutputTemperature.txt","w"); 
    if(output == NULL)
    {
        printf("Datei konnte nicht erstellt/geöffnet werden.");
        return -1;
    }
    fprintf(output, "time u_{o} u_{ntc} r_{ntc} t_{ntc} u_{lvl} height_{lvl}\n");
    
    for(int i = 0; i<400; i++)
    {
        double time = millis()/1000.0;
        double uref = 3.3;
        double untc = convertToVoltage(MCP3004_BASE);
        double rntc = calcRntcFromVoltage(untc);
        double tntc = kelvinToCelsius(calcTemperatureNTC(rntc));

        double uheight = convertToVoltage(MCP3004_BASE+1);
        double height = calcHeightFromVoltage(uheight);
        char buffer[20];
        lcdClear(lcd);
        if (height < MINNIVEAU)
        {
            lcdPosition(lcd, 0, 0); // Spalte 0, Zeile 0
            lcdPuts(lcd, "Aktuelles Niveau"); 
            lcdPosition(lcd, 0, 1); 
            sprintf(buffer,"%0.1f", height);
            lcdPuts(lcd, buffer); 
            lcdPuts(lcd, "%"); 
            lcdPuts(lcd, " - Alarm!"); 
            digitalWrite(motor_pin, LOW);
            digitalWrite(ledgreen_pin, LOW);
            digitalWrite(ledred_pin, HIGH);
        }else
        {
            lcdPosition(lcd, 0, 0); // Spalte 0, Zeile 0
            lcdPuts(lcd, "Temperatur:"); 
            lcdPosition(lcd, 0, 1); 
            sprintf(buffer,"%0.1f", tntc);
            lcdPuts(lcd, buffer); 
            lcdPuts(lcd, "\xdf"); 
            lcdPuts(lcd, "C"); 
            if(tntc >= 24)
            {
                digitalWrite(motor_pin, HIGH);
                lcdPuts(lcd, " - High!"); 
                digitalWrite(ledgreen_pin, HIGH);
                digitalWrite(ledred_pin, LOW);
            }else if(tntc < 20)
            {
                digitalWrite(motor_pin, LOW);
                lcdPuts(lcd, " - Low!"); 
                digitalWrite(ledgreen_pin, LOW);
                digitalWrite(ledred_pin, LOW);
            }else
            {
                lcdPuts(lcd, " - OK!"); 
            }

        }

        fprintf(output, "%0.6f %0.6f %0.6f %0.6f %0.6f %0.6f %0.6f\n", time, uref, untc, rntc, tntc, uheight, height);
        fflush(output);
        delay(250); // wait 0.25 sec
    } 
    fclose(output);

    lcdClear(lcd);
    lcdPuts(lcd, "Timeout!"); 

    pinMode(ledred_pin, INPUT); // Reset pin as input
    pinMode(ledgreen_pin, INPUT); // Reset pin as input
    pinMode(motor_pin, INPUT); // Reset pin as input
    return 0;
}


double convertToVoltage(int channel)
{
    double value = analogRead(channel);
    double voltage = value*3.3/1023;
    return voltage;
}

double calcRntcFromVoltage(double Untc)
{
    double R = 9930;
    double Rntc = Untc*R/(3.3-Untc);
    return Rntc;
}

double calcHeightFromVoltage(double Uheight)
{
    double scale = 100;
    if(Uheight <= 0.1)
    {
        Uheight = 0.4;
    }
    Uheight = Uheight-0.4;
    double height = abs((int)(Uheight*2*scale));
    return height;
}

double calcTemperatureNTC(double R)
{
    double A = 1.057071e-03;
    double B = 2.544913e-04;
    double C = 4.521886e-08;
    double temperatureK= A+B*log(R)+C*pow((log(R)),3);
    return 1/temperatureK;
}

double kelvinToCelsius(double kelvin)
{
    double celsius = kelvin -273.15;
    return celsius;
}


double readvoltage(int channel)
{
    double digital = analogRead(channel);
    double scaled = digital*3.3/1023;
    return scaled;
}

