#include <stdio.h>

int main()
{
    int n;
    int rev;
    printf("Enter a number: ");
    scanf("%d",&n);
    scanf("%d",&rev);
    for (int i=31;i>=0;i--){
        if (i == 2){
            printf("%d",rev);}
        printf("%d",(n>>i)&1);
    }
    return 0;
}