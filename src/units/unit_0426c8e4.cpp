#include "botw/paired_subtract.h"

extern "C" void fn_04265b2c(void*, void*) {}

extern "C" void fn_04265b30(void*) {}

extern "C" void* fn_0426ac30(void* storage, const void* left_values, const void* right_values) {
    using namespace paired_subtract;
    return subtract_pairs(static_cast<Pair*>(storage), static_cast<const Pair*>(left_values),
                          static_cast<const Pair*>(right_values));
}

extern "C" void* fn_0426b174(void* p, int i) { return *(char**)((char*)p + 0) + i * 4; }

extern "C" void* fn_0426b184(void* p) {
    unsigned n = *(unsigned*)((char*)p + 4);
    unsigned* b = *(unsigned**)((char*)p + 0);
    return b + (n - 1);
}

extern "C" unsigned fn_0426b19c(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" void fn_0426b1a4(void* object, int value) {
    *(int*)((char*)object + 4) = (*(int*)((char*)object + 4)) - value;
}

extern "C" void* fn_04270470(void* p, int i) { return *(char**)((char*)p + 0) + i * 2; }

extern "C" void* fn_04270480(void* p) {
    unsigned n = *(unsigned*)((char*)p + 4);
    char* b = *(char**)((char*)p + 0);
    return b + (n * 2 - 2);
}

extern "C" void fn_042704bc(void* p, unsigned v) { *(unsigned*)((char*)p + 4) = v; }

extern "C" void* fn_042704c4(void* p, int i) { return *(char**)((char*)p + 0) + i * 48; }
