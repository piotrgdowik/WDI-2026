#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define dlugosc 4

int main()
{
    int kod[dlugosc] = {0};

    srand((unsigned)time(NULL));

    for (int i = 0; i < dlugosc; i++)
        kod[i] = rand() % 10;

    int ile = 0;
    while (1)
    {
        int a[dlugosc] = {0};

        for (int i = 0; i < dlugosc; i++)
            if (scanf("%1d", &a[i]) != 1)
            {
                int c;
                while ((c = getchar()) != '\n' && c != EOF)
               ;
               puts("Bladne dane - jeszcze raz");
               i--;
            }

        ile++;

        int uzyty_kod[dlugosc] = {0};
        int uzyty_a[dlugosc] = {0};
        int dobre_miejsce = 0;
        int inne_miejsce = 0;

        for (int i = 0; i < dlugosc; i++)
            if (kod[i] == a[i])
            {
                dobre_miejsce++;
                uzyty_kod[i] = 1;
                uzyty_a[i] = 1;
            }

        for (int i = 0; i < dlugosc; i++)
        {
            if (uzyty_a[i])
                continue;
            for (int j = 0; j < dlugosc; j++)
                if (!uzyty_kod[j] && kod[j] == a[i])
                {
                    inne_miejsce++;
                    uzyty_kod[j] = 1;
                    uzyty_a[i] = 1;
                    break;
                }
        }
        printf("%d | %d\n", dobre_miejsce, inne_miejsce);

        if (dobre_miejsce == dlugosc)
            break;
    }

    printf("Poprawnie odgadnieto kod w %d podejsciach: ", ile);
    for (int i = 0; i < dlugosc; i++)
    {
        printf("%d", kod[i]);
    }
    printf("\n");

    return 0;
}
