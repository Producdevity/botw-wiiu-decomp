#include "botw/teardown.h"

extern "C" void fn_036a00ac(void* object, unsigned flags);

extern "C" void fn_0369f134(void* object, unsigned flags) {
    teardown::destroy<fn_036a00ac, 0, 0>(object, flags);
}

extern "C" void fn_0369f188(void* object, void* other) {
    *(unsigned char*)((char*)object + 37) = *(int*)other;
    *(unsigned char*)((char*)object + 36) = *(int*)((char*)other + 4);
}

extern "C" bool fn_0369f320(void* p) { return true; }

extern "C" void fn_0369f38c(void* object, unsigned flags) {
    teardown::destroy<fn_036a00ac, 0, 0>(object, flags);
}

extern "C" void fn_0369f3e0(void* p, const void* q) {
    *(unsigned*)((char*)p + 20) = *(const unsigned*)((const char*)q + 0);
}

extern "C" bool fn_0369f538(void* p) { return true; }
