#include <stdio.h>
#include <ctype.h>
int main()
{
    char slowo[21];
    int licznik = 0;
    char samogl[6]={'a','e','i','o','u','y'};
    int tab[6]={0};
    
    printf("Podaj slowo (maks. 20 znakow): ");
    if (scanf("%20s", slowo) != 1)
    {
        printf("Blad wczytywania\n");
        return 1;
    }

    for (int i = 0; slowo[i] != '\0'; i++) 
    {
        char c = (char)tolower(slowo[i]);
        
        for (int j = 0; j < 6; j++) 
        {
            if (c == samogl[j])
            {
              tab[j]++;
              licznik++;
              break;
             }
        }
    }
    printf("Liczba samoglosek: %d\n", licznik);
    for(int i=0;i<6;i++)
        printf("Samogloska %c wystapila: %d\n", samogl[i],tab[i]);
    return 0;
}
