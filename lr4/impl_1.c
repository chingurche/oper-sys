#include "library.h"

#ifdef _MSC_VER
#define EXPORT __declspec(dllexport)
#else
#define EXPORT
#endif

EXPORT int gcd_euclid(int a, int b) {
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

EXPORT float pi_leibniz(int k) {
    float pi = 0;
    int sign = 1;
    for (float n = 0; n < k; n++) {
        pi += (float)sign / (2*n + 1);
        sign = -sign;
    }
    return 4 * pi;
}
