#include "gcf.h"

int GCF(int A, int B)
{
    int g = 1;
    int limit = (A < B ? A : B);

    for (int i = 1; i <= limit; i++)
    {
        if (A % i == 0 && B % i == 0)
            g = i;
    }
    return g;
}