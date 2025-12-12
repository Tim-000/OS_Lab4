#include <stdio.h>
#include "gcf.h"
#include "e.h"

int main()
{
    int command;

    while (1)
    {
        printf("Введите команду: ");
        if (scanf("%d", &command) != 1)
            return 0;

        if (command == 1)
        {
            int a, b;
            scanf("%d %d", &a, &b);
            printf("GCF(%d, %d) = %d\n", a, b, GCF(a, b));
        }
        else if (command == 2)
        {
            int x;
            scanf("%d", &x);
            printf("E(%d) = %f\n", x, E(x));
        }
        else
        {
            printf("Неизвестная команда\n");
        }
    }

    return 0;
}
