#include "botw/paired_subtract.h"

extern "C" void fn_03f27cb4(int, int) {}

extern "C" void* fn_03f29fbc(void* storage, const void* left_values, const void* right_values) {
    using namespace paired_subtract;
    return subtract_pairs(static_cast<Pair*>(storage), static_cast<const Pair*>(left_values),
                          static_cast<const Pair*>(right_values));
}

extern "C" unsigned char data_105bb390[];

extern "C" void* fn_03f2a034() { return data_105bb390; }

extern "C" void* fn_03f2a15c(void* p, int i) { return *(char**)((char*)p + 0) + i * 16; }

extern "C" void* fn_03f2a16c(void* p) {
    unsigned n = *(unsigned*)((char*)p + 4);
    char* b = *(char**)((char*)p + 0);
    return b + (n * 16 - 16);
}

extern "C" unsigned fn_03f2a184(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" void* fn_03f2a354(void* p, int i) { return *(char**)((char*)p + 0) + i * 48; }

extern "C" unsigned fn_03f2a364(void* p) { return *(unsigned*)((char*)p + 4); }
