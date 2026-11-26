#include "library.h"

#ifdef _MSC_VER
#define EXPORT __declspec(dllexport)
#else
#define EXPORT
#endif

EXPORT int gcd_naive(int a, int b) {
    int min = (a < b) ? a : b;
    for (int n = min; n > 1; n--) {
        if (a%n != 0) continue;
        if (b%n != 0) continue;
        return n;
    }
    return 1;
}

EXPORT float pi_wallis(int k) {
    float pi = 1;
    for (float n = 1; n < k; n++) {
        pi *= (2*n) * (2*n);
        pi /= (2*n - 1) * (2*n + 1);
    }
    return 2 * pi;
}
