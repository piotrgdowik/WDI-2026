#include <stdio.h>

int main()
{
    const int odwazniki[4] = {1, 3, 9, 27};
    int masa_przedmiotu;

    if (scanf("%d", &masa_przedmiotu) != 1 || masa_przedmiotu < 1 || masa_przedmiotu > 40)
        return 1;

    int najlepszy_stan[4] = {0, 0, 0, 0};
    int aktualny_stan[4] = {0, 0, 0, 0};
    int najmniejsza_liczba = 5;
    
    for (int kombinacja = 0; kombinacja < 81; ++kombinacja)
    {
        int kopia = kombinacja;
        int suma_lewa = 0;
        int suma_prawa = 0;
        int uzyte_odwazniki = 0;

        for (int i = 0; i < 4; ++i) 
        {
            int reszta = kopia % 3;
            kopia /= 3;

            if (reszta == 0)
                aktualny_stan[i] = 0;
            else if (reszta == 1)
            {
                aktualny_stan[i] = -1;
                suma_lewa += odwazniki[i];
                uzyte_odwazniki++;
            }
            else
            {
                aktualny_stan[i] = 1;
                suma_prawa += odwazniki[i];
                uzyte_odwazniki++;
            }
        }

        if (masa_przedmiotu + suma_lewa == suma_prawa && uzyte_odwazniki < najmniejsza_liczba) 
        {
            najmniejsza_liczba = uzyte_odwazniki;
            for (int i = 0; i < 4; ++i) {
                najlepszy_stan[i] = aktualny_stan[i];
            }
        }
    }

    printf("Lewa: ");
    int wypisano_lewa = 0;
    for (int i = 0; i < 4; ++i)
        if (najlepszy_stan[i] == -1)
        {
            if (wypisano_lewa > 0)
                printf(", ");
            
            printf("%d", odwazniki[i]);
            wypisano_lewa++;
        }
        
    if (wypisano_lewa == 0)
        printf("brak");
        
    printf("\n");

    printf("Prawa: ");
    int wypisano_prawa = 0;
    for (int i = 0; i < 4; ++i) {
        if (najlepszy_stan[i] == 1) {
            if (wypisano_prawa > 0) {
                printf(", ");
            }
            printf("%d", odwazniki[i]);
            wypisano_prawa++;
        }
    }
    if (wypisano_prawa == 0)
        printf("brak");
    printf("\n");

    printf("Liczba odwaznikow: %d\n", najmniejsza_liczba);

    return 0;
}
