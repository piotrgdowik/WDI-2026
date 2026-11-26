#include <stdio.h>
int odwr(int a)
{
    int w=0;
    while(a!=0)
    {
        w=w*10+a%10;
        a=a/10;
    }
    return w;
}
int main()
{
    int a,b;
    printf("Podaj dwie licby: \n");
    scanf("%d %d",&a,&b);
    if(odwr(a)==b)
        printf("liczby sa lustrzane \n");
    else
        printf("liczby nie sa lustrzane \n");
    return 0;
}
