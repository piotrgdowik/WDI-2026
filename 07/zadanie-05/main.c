#include <stdio.h>

#define MAX_N 12

int main()
{
    int n;
    int wartosci[MAX_N + 1];

    if (scanf("%d", &n) != 1 || n < 2 || n > MAX_N || n % 2 != 0)
        return 1;

    int suma_calkowita = 0;
    for (int i = 1; i <= n; ++i)
    {
        if (scanf("%d", &wartosci[i]) != 1 || wartosci[i] < 1 || wartosci[i] > 30)
            return 1;
        suma_calkowita += wartosci[i];
    }


    if (suma_calkowita % 2 != 0)
    {
        printf("brak\n");
        return 0;
    }

    int cel_grupy = suma_calkowita / 2;
    int rozmiar_grupy = n / 2;

    int grupa1[MAX_N / 2 + 1];
    grupa1[1] = 1;


    int pozycja = 2;
    int kandydat = 2;

    while (pozycja >= 2)
    {
        if (kandydat > n - (rozmiar_grupy - pozycja))
        {
            pozycja--;
            if (pozycja >= 2)
                kandydat = grupa1[pozycja] + 1;
            continue;
        }

        grupa1[pozycja] = kandydat;

        if (pozycja == rozmiar_grupy)
        {
            int suma1 = 0;
            for (int i = 1; i <= rozmiar_grupy; ++i)
                suma1 += wartosci[grupa1[i]];

            if (suma1 == cel_grupy)
            {
                for (int i = 1; i <= rozmiar_grupy; ++i)
                {
                    if (i > 1)
                        printf(" ");
                    printf("%d", grupa1[i]);
                }
                printf("\n");
                return 0;
            }

            kandydat++;
        }
        else
        {
            pozycja++;
            kandydat++;
        }
    }

    printf("brak\n");
    return 0;
}
