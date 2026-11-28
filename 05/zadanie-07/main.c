#include <stdio.h>
#include <stdlib.h>
#include <time.h>
int main()
{
    int tab[10][10][10];
    srand(time(NULL));

    for (int z = 0; z < 10; z++) 
        for (int y = 0; y < 10; y++) 
            for (int x = 0; x < 10; x++) 
                tab[z][y][x] = rand() % 10;

    for (int z = 0; z < 10; z++)
    {
        printf("Warstwa %d:\n", z + 1);
        for (int y = 0; y < 10; y++)
        {
            printf("|");
            for (int x = 0; x < 10; x++) 
                printf(" %d |", tab[z][y][x]);
            printf("\n");
        }
        printf("\n");
    }

    return 0;
}
