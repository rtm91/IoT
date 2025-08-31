#include <wiringPi.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <mcp3004.h>
#include <mcp4802.h>

#define MCP3004_BASE 100
#define MCP4802_BASE 120
#define SPI_CHAN_0 0
#define SPI_CHAN_1 1
#define R1 10.31
#define R2 32.93
#define R3 74.52

double readvoltage(int channel)
{
    double digital = analogRead(channel);
    double scaled = digital*3.3/1023;
    return scaled;
}

int main(void)
{
    wiringPiSetup();
    mcp3004Setup(MCP3004_BASE, SPI_CHAN_0);
    mcp4802Setup(MCP4802_BASE, SPI_CHAN_1);
    int mode = 0;
    int value = 0;
    int R = 0;
    int cycles = 0;
    double measureU0 = 0;   //Gemessene Ausgangsspanniung U0 in Volt (vom ADC)
    double measureUR = 0;   //Gemessene Spannung UR in Volt (nach LED) 
    double calcUP = 0;      //Berechnete Spannung an LED in V
    double calcI = 0;       //Berechneter Strom in mA
    int digitalInU0 = 0;
    int digitalInUR = 0;
    int digitalOutU0 = 0;
    char LEDColour[10] = {'\0'};
    char file[20]={'\0'};

    printf("Welchen Messaufbau verwenden Sie: ");
    scanf("%d", &mode);
    printf("Welche LED Farbe messen Sie: ");
    scanf("%s",LEDColour);
    switch(mode)
    {
        case 1:
        strcat(file,".//10ohm") ;
        R = R1;
        break;

        case 2:
        strcat(file,".//33ohm");
        R = R2;
        break;

        case 3:
        strcat(file,".//75ohm");
        R= R3;
        break;

        default:
        printf("Modus nicht verfügbar!\n");
        return -1;
    }
    strcat(file, LEDColour);
    strcat(file, ".txt\0");
    printf("%s", file);

    FILE *output = fopen(file,"w"); 
    if(output == NULL)
    {
        printf("Datei konnte nicht erstellt/geöffnet werden.");
        return -1;
    }
    fprintf(output, "u_{p} u_{o} u_{r} i ad_{0} ad_{1} da_{0} r\n");

    do
    {
        analogWrite(MCP4802_BASE, value);
        delay(100);
        digitalOutU0 = value;
        digitalInU0 = analogRead(MCP3004_BASE);
        digitalInUR = analogRead(MCP3004_BASE+1);
        measureU0 = readvoltage(MCP3004_BASE);
        measureUR = readvoltage(MCP3004_BASE+1);

        calcUP = measureU0-measureUR;
        calcI = measureUR / R * 1000;

        fprintf(output, "%0.6lf %0.6lf %0.6lf %0.6lf %d %d %d %d\n", calcUP, measureU0, measureUR, calcI, digitalInU0, digitalInUR, digitalOutU0, R);
        //fflush(output);

        value=value+1;
        if (value > 255)
        {
            value = 0;
            cycles++;
        }
        
    }while(cycles == 0);//1
    value = 0;
    analogWrite(MCP4802_BASE, value);

    fclose(output);
    return 0;
}
