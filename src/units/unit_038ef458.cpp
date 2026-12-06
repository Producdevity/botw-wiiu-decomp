#include "botw/zeroed_pair.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_038edd2c(void* storage) {
    if (!storage)
        return fn_0308e578(12);
    return storage;
}

extern "C" void* fn_038ee0f8(void* storage) { return zeroed_pair::construct(storage); }

extern "C" void fn_038ee174(int, void*) {}

extern "C" void fn_038ee178() {}
