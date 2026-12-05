#include <stdio.h>
int main()
{
    int tab[3][3]={0};
  
    puts("Podaj 9 liczb calkowitych");  
    for(int i=0;i<3;i++)
        for(int j=0;j<3;j++)
            scanf("%d",&tab[i][j]);
                
    putchar('\n');
    
    for(int i=0;i<3;i++)
    {
        for(int j=0;j<3;j++)
            printf("%d",tab[i][j]);
        putchar('\n');
    }
    
    putchar('\n');
    
    for(int i=0;i<3;i++)
    {
        for(int j=0;j<3;j++)
                printf("%d",tab[j][i]);
        putchar('\n');
    }

    return 0;
}
