#include "botw/zeroed_pair.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_035716c4(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

extern "C" void* fn_03571a90(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void fn_03571ad0(int, void*) {}

extern "C" void fn_03571ad4() {}

extern "C" char* data_1047c390;

extern "C" int fn_03571ad8() { return *(int*)((char*)data_1047c390 + 64); }
