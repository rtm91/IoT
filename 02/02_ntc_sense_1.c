#include <wiringPi.h>
#include <stdio.h>
#include <stdlib.h>
#include <mcp3004.h>
#include <math.h>

#define MCP3004_BASE 100
#define SPI_CHAN 0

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

int main(void)
{
    wiringPiSetup();
    mcp3004Setup(MCP3004_BASE, SPI_CHAN);

    FILE *output = fopen(".//OutputTemperature.txt","w"); 
    if(output == NULL)
    {
        printf("Datei konnte nicht erstellt/geöffnet werden.");
        return -1;
    }
    fprintf(output, "time u_{o} u_{ntc} r_{ntc} t_{ntc}\n");
    
    for(int i = 0; i<400; i++)
    {
        double time = millis()/1000.0;
        double uref = 3.3;
        double untc = convertToVoltage(MCP3004_BASE);
        double rntc = calcRntcFromVoltage(untc);
        double tntc = kelvinToCelsius(calcTemperatureNTC(rntc));
        
        fprintf(output, "%0.6f %0.6f %0.6f %0.6f %0.6f\n", time, uref, untc, rntc,tntc);
        fflush(output);
        delay(250); // wait 0.25 sec
    } 
    fclose(output);
    return 0;
}