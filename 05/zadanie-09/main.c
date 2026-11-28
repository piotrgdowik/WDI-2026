#include <stdio.h>

#define MAX_ROZMIAR 6

int wczytaj_macierz(int macierz[MAX_ROZMIAR][MAX_ROZMIAR], int *wiersze, int *kolumny)
{
    printf("Podaj liczbe wierszy i kolumn (1-%d): ", MAX_ROZMIAR);
    if (scanf("%d %d", wiersze, kolumny) != 2)
        return 0;

    if (*wiersze < 1 || *wiersze > MAX_ROZMIAR || *kolumny < 1 || *kolumny > MAX_ROZMIAR)
        return 0;

    printf("Podaj elementy macierzy (%d x %d):\n", *wiersze, *kolumny);
    for (int i = 0; i < *wiersze; i++)
        for (int j = 0; j < *kolumny; j++)
            if (scanf("%d", &macierz[i][j]) != 1)
                return 0;

    return 1;
}

void wyswietl_macierz(int macierz[MAX_ROZMIAR][MAX_ROZMIAR], int wiersze, int kolumny)
{
    printf("\nMacierz (%d x %d):\n", wiersze, kolumny);
    for (int i = 0; i < wiersze; i++)
    {
        for (int j = 0; j < kolumny; j++)
            printf("%4d ", macierz[i][j]);

        printf("\n");
    }
}

int main(void)
{
    int macierz[MAX_ROZMIAR][MAX_ROZMIAR];
    int wiersze = 0;
    int kolumny = 0;

    if (!wczytaj_macierz(macierz, &wiersze, &kolumny))
    {
        printf("Nieprawidlowy rozmiar lub blad wejscia\n");
        return 1;
    }

    wyswietl_macierz(macierz, wiersze, kolumny);
    return 0;
}
