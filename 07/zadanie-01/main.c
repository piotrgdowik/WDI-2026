#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void)
{
    srand(time(NULL));
    int x = rand() % 100 + 1;
    int a = 0;
    int ile = 0;

    while (1) 
    {
        if (scanf("%d", &a) != 1) 
        {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            printf("niepoprawne wejscie; podaj liczbe calkowita od 1 do 100\n");
            if (ch == EOF)
                break;
            
            continue;
        }

        if (a < 1 || a > 100) 
        {
            printf("liczba poza zakresem\n");
            continue;
        }

        ile++;

        if (a < x)
            printf("wieksza\n");
        else if (a > x)
            printf("mniejsza\n");
        else
        {
            printf("trafiono; liczba prob: %d\n", ile);
            break;
        }
    }

    return 0;
}
