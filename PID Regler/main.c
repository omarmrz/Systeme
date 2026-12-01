
#include <stdio.h>

int main(void) {
    double solltemperatur = 22.0;
    double temperatur = 20.0;
    double kp = 1.0;
    double ki = 0.1;
    double kd = 0.2;
    double integral = 0.0;
    double letzter_fehler = solltemperatur - temperatur;

    FILE* datei = fopen("simulation_pid.csv", "w");
    if (datei == NULL) {
        printf("Datei konnte nicht geoeffnet werden.\n");
        return 1;
    }

    fprintf(datei, "Schritt,Temperatur,Solltemperatur,Heizleistung\n");