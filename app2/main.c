#include <stdio.h>
#include <stdlib.h>
#include <dlfcn.h>

typedef float (*E_func)(int);
typedef int (*GCF_func)(int, int);

#define LIB1_PATH "../lib1/libimpl1.so"
#define LIB2_PATH "../lib2/libimpl2.so"

int main()
{
    void *lib_handle1 = dlopen(LIB1_PATH, RTLD_LAZY);
    void *lib_handle2 = dlopen(LIB2_PATH, RTLD_LAZY);

    if (!lib_handle1 || !lib_handle2)
    {
        fprintf(stderr, "Ошибка загрузки библиотек: %s\n", dlerror());
        return 1;
    }

    E_func E1 = (E_func)dlsym(lib_handle1, "E");
    GCF_func GCF1 = (GCF_func)dlsym(lib_handle1, "GCF");

    E_func E2 = (E_func)dlsym(lib_handle2, "E");
    GCF_func GCF2 = (GCF_func)dlsym(lib_handle2, "GCF");

    if (!E1 || !E2 || !GCF1 || !GCF2)
    {
        fprintf(stderr, "Ошибка поиска символа: %s\n", dlerror());
        return 1;
    }

    E_func current_E = E1;
    GCF_func current_GCF = GCF1;

    int command;
    while (1)
    {
        printf("Введите команду: ");
        int ret = scanf("%d", &command);
        if (ret != 1)
        {
            if (feof(stdin))
            {
                printf("\nКонец ввода, выход\n");
                break;
            }
            int c;
            while ((c = getchar()) != '\n' && c != EOF)
                ;
            printf("Неверная команда, попробуйте снова\n");
            continue;
        }

        switch (command)
        {
        case 0:
            if (current_E == E1)
            {
                current_E = E2;
                current_GCF = GCF2;
            }
            else
            {
                current_E = E1;
                current_GCF = GCF1;
            }
            printf("Библиотека переключена\n");
            break;

        case 1:
        {
            int a, b;
            if (scanf("%d %d", &a, &b) != 2)
            {
                printf("Ошибка ввода аргументов\n");
                break;
            }
            int g = current_GCF(a, b);
            printf("GCF(%d, %d) = %d\n", a, b, g);
            break;
        }

        case 2:
        {
            int x;
            if (scanf("%d", &x) != 1)
            {
                printf("Ошибка ввода аргумента\n");
                break;
            }
            float res = current_E(x);
            printf("E(%d) = %f\n", x, res);
            break;
        }

        default:
            printf("Неизвестная команда\n");
        }
    }

    dlclose(lib_handle1);
    dlclose(lib_handle2);
    return 0;
}
