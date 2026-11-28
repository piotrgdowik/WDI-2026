#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 3

int main() 
{
    int tab[N][N][N][N][N];
    int wybor;

    srand(time(NULL));

    for (int zb = 0; zb < N; zb++)
        for (int ze = 0; ze < N; ze++)
            for (int k = 0; k < N; k++)
                for (int wa = 0; wa < N; wa++)
                    for (int wi = 0; wi < N; wi++)
                        tab[zb][ze][k][wa][wi] = rand() % 10;

    do 
    {
        printf("\n1 - Wyswietl wybrana warstwe\n");
        printf("2 - Edytuj wartosc\n");
        printf("0 - Wyjscie\n");
        printf("Wybierz opcje: ");
        if (scanf("%d", &wybor) != 1) {
            printf("Blad wejscia.\n");
            return 1;
        }

        if (wybor == 1) 
        {
            int zb, ze, k, wa;
            printf("Podaj indeksy (zbior zestaw kostka warstwa) [0-2]: ");
            if (scanf("%d %d %d %d", &zb, &ze, &k, &wa) == 4 &&
                zb >= 0 && zb < N && ze >= 0 && ze < N &&
                k >= 0 && k < N && wa >= 0 && wa < N) 
            {
                printf("Zbior %d, Zestaw %d, Kostka %d, Warstwa %d:\n", zb, ze, k, wa);
                for (int wi = 0; wi < N; wi++)
                    printf("Wiersz %d: %d\n", wi, tab[zb][ze][k][wa][wi]);
            }
            else 
                printf("Nieprawidlowe indeksy\n");
        }
        else if (wybor == 2) 
        {
            int zb, ze, k, wa, wi, nowa;
            printf("Podaj indeksy (zbior zestaw kostka warstwa wiersz) [0-2]: ");
            if (scanf("%d %d %d %d %d", &zb, &ze, &k, &wa, &wi) == 5 &&
                zb >= 0 && zb < N && ze >= 0 && ze < N &&
                k >= 0 && k < N && wa >= 0 && wa < N && wi >= 0 && wi < N) 
            {
                printf("Nowa wartosc: ");
                if (scanf("%d", &nowa) == 1) 
                {
                    tab[zb][ze][k][wa][wi] = nowa;
                    printf("Zapisano\n");
                }
            }
            else 
                printf("Nieprawidlowe indeksy\n");
        }
    } while (wybor != 0);

    return 0;
}
