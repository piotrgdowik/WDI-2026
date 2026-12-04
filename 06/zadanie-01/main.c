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

int pomnoz_macierze(int A[MAX_ROZMIAR][MAX_ROZMIAR], int wA, int kA,
                    int B[MAX_ROZMIAR][MAX_ROZMIAR], int wB, int kB,
                    int C[MAX_ROZMIAR][MAX_ROZMIAR], int *wC, int *kC)
{
    if (kA != wB)
        return -1;

    *wC = wA;
    *kC = kB;

    for (int i = 0; i < *wC; i++)
        for (int j = 0; j < *kC; j++)
        {
            C[i][j] = 0;
            for (int k = 0; k < kA; k++)
                C[i][j] += A[i][k] * B[k][j];
        }

    return 0;
}

int main(void)
{
    int A[MAX_ROZMIAR][MAX_ROZMIAR], B[MAX_ROZMIAR][MAX_ROZMIAR], C[MAX_ROZMIAR][MAX_ROZMIAR];
    int wA, kA, wB, kB, wC, kC;
    int wybor;

    do
    {
        printf("\n1. Pomnoz macierze\n");
        printf("0. Wyjscie\n");
        printf("Wybierz: ");
        scanf("%d", &wybor);

        if (wybor == 1)
        {
            printf("\nMacierz A:\n");
            if (!wczytaj_macierz(A, &wA, &kA))
            {
                printf("Bledne dane\n");
                continue;
            }

            printf("\nMacierz B:\n");
            if (!wczytaj_macierz(B, &wB, &kB))
            {
                printf("Bledne dane\n");
                continue;
            }

            if (pomnoz_macierze(A, wA, kA, B, wB, kB, C, &wC, &kC) == -1)
                printf("Nie mozna pomnozyc tych macierzy\n");
            else
            {
                printf("\nWynik:");
                wyswietl_macierz(C, wC, kC);
            }
        }
    } while (wybor != 0);

    return 0;
}
