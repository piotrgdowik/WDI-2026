#include <stdio.h>
int main()
{
    int tab[4][4];
    
    printf("Podaj 16 liczb: ");
    for(int i=0;i<4;i++)
        for(int j=0;j<4;j++)
            scanf("%d",&tab[i][j]);

    printf("\n");        

    for(int i=0;i<4;i++)
    {
        for(int j=0;j<3;j++)
            for(int k=0;k<3-j;k++)
                if(tab[i][k]>tab[i][k+1])
                    {
                        int temp=tab[i][k];
                        tab[i][k]=tab[i][k+1];
                        tab[i][k+1] = temp;
                    }
        for(int j=0;j<4;j++)        
            printf(" %d ",tab[i][j]);
        printf("\n");
    }
    return 0;
}
