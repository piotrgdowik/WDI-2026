#include <stdio.h>

#define MAX_OSOB 30

int main()
{
    int n, cel;

    if (scanf("%d %d", &n, &cel) != 2 || n < 2 || n > MAX_OSOB || cel < 1 || cel > n)
        return 1;

    for (int krok = 1; krok <= n; ++krok)
    {
        int kolejka[MAX_OSOB];
        int odpadli[MAX_OSOB];
        int liczba_pozostalych = n;
        int liczba_odpadlych = 0;

        for (int i = 0; i < n; ++i)
            kolejka[i] = i + 1;

        int pozycja = 0;

        while (liczba_pozostalych > 1)
        {

            pozycja = (pozycja + krok - 1) % liczba_pozostalych;

            odpadli[liczba_odpadlych] = kolejka[pozycja];
            liczba_odpadlych++;

            for (int i = pozycja; i < liczba_pozostalych - 1; ++i)
                kolejka[i] = kolejka[i + 1];

            liczba_pozostalych--;

            if (pozycja == liczba_pozostalych)
                pozycja = 0;
        }

        if (kolejka[0] == cel)
        {
            printf("Krok: %d\n", krok);

            printf("Odpadaja:");
            for (int i = 0; i < liczba_odpadlych; ++i)
                printf(" %d", odpadli[i]);

            printf("\n");

            printf("Pozostaje: %d\n", kolejka[0]);
            return 0;
        }
    }

    printf("brak\n");
    return 0;
}
