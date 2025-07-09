    #include <stdio.h>
    #include <walter.h> 

    int gustavo(int los_polos, int hermanos){
        if(los_polos>hermanos){
            return los_polos + hermanos;
        }else return 0;
    }

    static int lab(int water, int bucket){
        if (water + bucket == 2){
            return 1;
        }
    } 