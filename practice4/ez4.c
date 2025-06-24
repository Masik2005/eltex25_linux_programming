#include <stdio.h>

int main()
{
    int n;
    printf("Enter a number: \n");
    scanf("%d",&n);
    
    int rev;
    printf("Enter a zamena 3 baita \n");
    scanf("%d",&rev);
    if (rev == 0){
        n = n & ~(1<<2);
    }
    else if(rev == 1) n = n|(1<<2);
    else{
        printf("ti poputal");
    }
    for (int i = 31; i>=0;i--){
        printf("%d",(n>>i)&1);
    }
}