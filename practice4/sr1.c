#include <stdio.h>

int bit_paritet(n){
    int count;
    for (int i=31;i>=0;i--){
        if ((n>>i)&1 == 1)
        {
            count++;
        }
    }
    if (count % 2 == 0){
        return 1;
    }
    else
        return 0;
    
}
int main()
{
    int n;
    printf("Enter a number: ");
    scanf("%d",&n);
    printf("%d",bit_paritet(n));
    return 0;
}
