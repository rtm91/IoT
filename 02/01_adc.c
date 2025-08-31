#include <wiringPi.h>
#include <stdio.h>
#include <stdlib.h>
#include <mcp3004.h>

#define MCP3004_BASE 100
#define SPI_CHAN 0

int main(void)
{
    wiringPiSetup();
    mcp3004Setup(MCP3004_BASE, SPI_CHAN);

    FILE *output = fopen(".//OutputADC.txt","w"); 
    if(output == NULL)
    {
        printf("Datei konnte nicht erstellt/geöffnet werden.");
        return -1;
    }
    
    for(int i = 0; i<600; i++)
    {
        int value = analogRead(MCP3004_BASE + 3);
        fprintf(output, "%d %d\n", millis(), value);
        fflush(output);
        delay(100); // wait 0.1 sec
    } 
    fclose(output);
    
    return 0;
}