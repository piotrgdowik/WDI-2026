#include<stdio.h>
#include<stdlib.h>
struct punkt 
{
  int x;
  int y;
};
int odleglosc(const struct punkt *a,const struct punkt *b)
{
    return abs(a->x-b->x)+abs(a->y-b->y);
}
int main()
{
  struct punkt a = {0};
  struct punkt b = {0};
  puts("Podaj dwa punkty o współrzędnych od -1000 do 1000:");
  scanf("%d %d",&a.x,&a.y);
  scanf("%d %d",&b.x,&b.y);
  if((a.x<-1000 || a.x>1000)||(a.y<-1000 || a.y>1000)||(b.x<-1000 || b.x>1000)||(b.y<-1000 || b.y>1000))
    {
        puts("Bledne dane");
        return 1;
    }
    
    printf("Punkt: %d %d jest odlegly o %d od punktu %d %d",a.x,a.y,odleglosc(&a,&b),b.x,b.y);
    
  return 0;
}
