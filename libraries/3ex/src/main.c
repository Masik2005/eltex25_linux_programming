#include <stdio.h>
#include <dlfcn.h>  

int main() {
    void* lib = dlopen("./libapp.so", RTLD_LAZY);  
    if (!lib) {
        printf("Ошибка: %s\n", dlerror());
        return 1;
    }

    int (*gustavo)(int, int) = (int (*)(int, int))dlsym(lib, "gustavo");
    printf("gustavo(5,3) = %d\n", gustavo(5, 3));  

    void (*result)(const char*) = (void (*)(const char*))dlsym(lib, "result");
    result("Эй, Скайлер!");  

    int (*func)(int*) = (int (*)(int*))dlsym(lib, "func");
    int num = 100;
    func(&num);  
    printf("num после func = %d\n", num);

    dlclose(lib);  
    return 0;
}