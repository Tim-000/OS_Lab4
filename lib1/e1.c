#include "e.h"
#include <math.h>

float E(int x)
{
    return powf(1.0f + 1.0f / x, x);
}