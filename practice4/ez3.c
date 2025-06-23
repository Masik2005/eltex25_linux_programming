#include <stdio.h>

int main()
{
    int n;
    int count=0;
    printf("Enter a number: ");
    scanf("%d",&n);
    for (int i=31;i>=0;i--){
        if ((n>>i)&1 == 1)
        {
            count++;
        }
    }
    printf("%d",count);
    return 0;
}