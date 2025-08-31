#include <wiringPi.h>
#include <sys/time.h>
#include <stdio.h>
#include <math.h>

#define MAX 10

int main()
{
    wiringPiSetup();
     
    int index = 0;
    double buffer[MAX] = {0};
    double max = 0;
    double min = 0;
    double avg = 0;
    double sum = 0;
    double mad = 0;

    double time_start;
    double time_end;
    double time_diff;

    double v;

    const int TRIG_pin = 0; // WiringPi pin 0 equals pin 17 on the GPIO header
    const int ECHO_pin = 2; // WiringPi pin 2 equals pin 27 on the GPIO header

    pinMode(TRIG_pin, OUTPUT);
    pinMode(ECHO_pin, INPUT);

    digitalWrite(TRIG_pin, LOW);   

    // Endlosschleife
    while (1==1){
        if (index >= MAX)
        {
            for(int i = 0; i < index; i++)
            {
                if(i==0)
                {
                    max = buffer[i];
                    min = buffer[i];
                    sum = 0;
                }

                if(max < buffer[i])
                {
                    max = buffer[i];
                }
                if(min > buffer[i])
                {
                    min = buffer[i];
                }
                sum = sum + buffer[i];
            }
            avg = sum/MAX;
            index = 0;

        // Berechnung der mittleren absoluten Abweichung
        mad = 0;
        for(int i = 0; i < MAX; i++)
        {
        mad += fabs(buffer[i] - avg);
        }
        mad = mad / MAX;

        printf("MIN = %.2f cm \t AVG = %.2f cm [+-%.2f mm] \t MAX = %.2f cm\n",min ,avg ,mad*10,max);
        }


        // TRIG kurz auf High setzten
        digitalWrite(TRIG_pin,HIGH);
        delayMicroseconds(2000);
        digitalWrite(TRIG_pin,LOW);

        // Warten bis Ultraschall-Distanz-Sensor 8 mal einen Burst absendet
        // waehrenddessen ist der ECHO pin auf LOW

        // Warten bis ECHO auf HIGH geht (Startzeit)
        while (digitalRead(ECHO_pin) == LOW);
        time_start = micros();

        // Warten bis ECHO wieder auf LOW geht (Endzeit)
        while (digitalRead(ECHO_pin) == HIGH);
        time_end = micros();
        time_diff = time_end - time_start;

        // Umrechnung in Distanz (Schallgeschwindigkeit: 34700 cm/s)
        // Da das Signal hin und zurück läuft, teilen wir durch 2
        v = (time_diff * 0.0347) / 2;
        buffer[index] = v;
        printf("Entfernung: %.2f cm\n", v);
        delay(500); // kleine Pause zwischen Messungen

        index++;
    }


}
