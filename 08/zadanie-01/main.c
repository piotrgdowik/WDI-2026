#include <stdio.h>

#define MAKS 6

int main(void)
{
    int n, m;
    int incydencja[MAKS][MAKS];

    if (scanf("%d %d", &n, &m) != 2)
        return 1;

    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            incydencja[i][j] = 0;

    for (int j = 0; j < m; j++)
    {
        int u, v;
        scanf("%d %d", &u, &v);
        incydencja[u - 1][j] = 1;
        incydencja[v - 1][j] = 1;
    }

    printf("Macierz incydencji:\n");
    if (m == 0)
        printf("brak krawedzi\n");
    else 
    {
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < m; j++)
            {
                printf("%d", incydencja[i][j]);
                if (j < m - 1)
                    printf(" ");
            }
            printf("\n");
        }
    }

    int stopnie[MAKS];
    int wybrany_idx = 0; 
    int max_stopien = -1;

    for (int i = 0; i < n; i++)
    {
        int suma = 0;
        for (int j = 0; j < m; j++)
            suma += incydencja[i][j];
        stopnie[i] = suma;

        if (stopnie[i] > max_stopien)
        {
            max_stopien = stopnie[i];
            wybrany_idx = i;
        }
    }

    printf("Stopnie:");
    for (int i = 0; i < n; i++)
        printf(" %d", stopnie[i]);
        
    printf("\n");

    printf("Wybrany wierzcholek: %d\n", wybrany_idx + 1);

    printf("Sasiedzi:");
    int ma_sasiadow = 0;

    for (int k = 0; k < n; k++)
    {
        if (k == wybrany_idx)
            continue;

        int jest_sasiadem = 0;
        for (int j = 0; j < m; j++)
            if (incydencja[wybrany_idx][j] == 1 && incydencja[k][j] == 1)
            {
                jest_sasiadem = 1;
                break;
            }

        if (jest_sasiadem)
        {
            printf(" %d", k + 1);
            ma_sasiadow = 1;
        }
    }

    if (!ma_sasiadow)
        printf(" brak");

    printf("\n");

    return 0;
}
