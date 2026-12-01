#include "comparators.h"

int default_int_compare(const void *a, const void *b) {
    int x = *(const int *)a;
    int y = *(const int *)b;

    if (x < y) {
        return -1;
    }

    if (x > y) {
        return 1;
    }

    return 0;
}

int desc_int_compare(const void *a, const void *b) {
    return -1 * default_int_compare(a, b);
}
