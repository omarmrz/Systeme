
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

    for (int i = 1; i <= 100; i++) {
        double fehler = solltemperatur - temperatur;
        integral += fehler;
        double aenderung = fehler - letzter_fehler;
        double heizleistung = kp * fehler + ki * integral + kd * aenderung;
        letzter_fehler = fehler;

        if (heizleistung > 1.0) {
            heizleistung = 1.0;
        } else if (heizleistung < 0.0) {
            heizleistung = 0.0;
        }

        temperatur += 0.6 * heizleistung - 0.1;

        fprintf(datei, "%d,%.2f,%.2f,%.2f\n",
                i, temperatur, solltemperatur, heizleistung * 100.0);
        printf("Schritt: %d | Temperatur: %.2f C | Heizung: %.1f %%\n",
               i, temperatur, heizleistung * 100.0);
    }

    fclose(datei);
    return 0;
}