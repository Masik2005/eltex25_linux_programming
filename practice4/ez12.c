#include <stdio.h>

int main()
{
    int n;
    printf("Enter a number: ");
    scanf("%d",&n);
    for (int i=8;i>=0;i--){
        printf("%d",(n>>i)&1);
    }
    return 0;
}