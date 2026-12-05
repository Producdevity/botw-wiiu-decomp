#include "botw/teardown.h"

extern "C" void fn_02491da0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int fn_02491db4(int, int value) {
    int quotient = value / 9;
    if (0 < quotient) {
        return quotient;
    }
    quotient = 1;
    return quotient;
}

extern "C" int fn_02491dd8(int, int value) {
    int quotient = value / 9;
    if (0 < quotient) {
        return quotient;
    }
    quotient = 1;
    return quotient;
}
