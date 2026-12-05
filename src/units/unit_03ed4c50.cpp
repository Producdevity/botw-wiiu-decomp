#include "botw/paired_subtract.h"

extern "C" void* fn_03ed4c6c(void* storage, const void* left_values, const void* right_values) {
    using namespace paired_subtract;
    return subtract_pairs(static_cast<Pair*>(storage), static_cast<const Pair*>(left_values),
                          static_cast<const Pair*>(right_values));
}

extern "C" void* fn_03ed4c90(void* p, int i) { return *(char**)((char*)p + 0) + i * 48; }

extern "C" unsigned fn_03ed4ca0(void* p) { return *(unsigned*)((char*)p + 4); }
