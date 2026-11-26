#include <stdio.h>
void int_na_napis(int liczba, char ciag[]) 
{
    int i = 0;

    if (liczba == 0)
    {
        ciag[i++] = 48;
        ciag[i] = '\0';
        return;
    }

    if (liczba < 0)
    {
        ciag[i++] = 45;
        liczba = -liczba;
    }

    int start = i;

    while (liczba > 0) 
    {
        int cyfra = liczba % 10;
        ciag[i++] = 48 + cyfra;
        liczba /= 10;
    }

    ciag[i] = '\0';

    
    for (int lewy = start, prawy = i - 1; lewy < prawy; lewy++, prawy--) 
    {
        char tmp = ciag[lewy];
        ciag[lewy] = ciag[prawy];
        ciag[prawy] = tmp;
    }
}

int main(void) 
{
    int liczba;
    char napis[20];

    printf("Podaj liczbe: ");
    scanf("%d", &liczba);
    int_na_napis(liczba, napis);
    printf("Napis: %s\n", napis);

    return 0;
}
