#include <wiringPi.h>
#include <stdio.h>
#include <stdlib.h>
#include <mcp3004.h>
#include <mcp4802.h>

#define MCP3004_BASE 100
#define MCP4802_BASE 120
#define SPI_CHAN_0 0
#define SPI_CHAN_1 1

double  readvoltage(int channel)
{
    double digital = 255/2.048 * analogRead(channel);
    double scaled = digital*3.3/1023;
    return scaled;
}

int main(void)
{
    wiringPiSetup();
    mcp3004Setup(MCP3004_BASE, SPI_CHAN_0);
    mcp4802Setup(MCP4802_BASE, SPI_CHAN_1);
    int value = 0;
    int cycles = 0;
    double measurement = 0;

    FILE *output = fopen(".//OutputAnalogRead.txt","w"); 
    if(output == NULL)
    {
        printf("Datei konnte nicht erstellt/geöffnet werden.");
        return -1;
    }

    do
    {
        analogWrite(MCP4802_BASE, value);
        measurement = readvoltage(MCP3004_BASE);
        printf("%.0f\n",measurement);
        value=value+1;
        if (value > 255)
        {
            value = 0;
            cycles++;
        }

        fprintf(output, "%d %0.1f\n", millis(), measurement);
        fflush(output);

        delay(10);
    }while(1);//1

    fclose(output);
    return 0;
}
