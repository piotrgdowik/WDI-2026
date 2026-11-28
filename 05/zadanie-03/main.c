#include <stdio.h>
int suma(int a)
{
    int w=0;
    while(a!=0)
    {
        w+=a%10;
        a=a/10;
    }
    return w;
}
int iloczyn(int a)
{
    if(a==0)
    return 0;
    
    int w=1;
    while(a!=0)
    {
        w*=a%10;
        a=a/10;
    }
    return w;
}
int main()
{
    int a;
    printf("Podaj liczbe: \n");
    if(scanf("%d",&a)==1)
        {
            if(a<0)
                a*=-1;

            if(a==suma(a))
                printf("I. Podana liczba ma sume cyfr rowna samej sobie\n");
            else
                printf("I. Podana liczba NIE ma sumy cyfr rownej samej sobie\n");
            if(a==iloczyn(a))
                printf("II. Podana liczba ma iloczyn cyfr rowna samej sobie\n");
            else
                printf("II. Podana liczba NIE ma iloczynu cyfr rownej samej sobie\n");
        }
    else
        printf("Podana wartosc jest nieprawidlowa\n");

    return 0;
}
