#include "botw/teardown.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_10179094[];

extern "C" void* fn_029afc70(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_030ff6a0(storage, arg);
    *(const void**)((char*)storage + 16) = data_10179094;
    return storage;
}

extern "C" void fn_029afcd4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029afce8(void* p) { return true; }

extern "C" void fn_029afcf0(void* self) {
    char* a = *reinterpret_cast<char**>(self);
    char* b = *reinterpret_cast<char**>(a + 908);
    if (b) {
        *reinterpret_cast<unsigned char*>(b + 620) |= 8;
    }
}

extern "C" unsigned data_104f6494;

extern "C" float data_104f6498;

extern "C" float data_104f649c;

extern "C" unsigned data_104f64a0;

extern "C" const float data_1017908c;

extern "C" const float data_10179090;

extern "C" void fn_029afd38() {
    data_104f6494 = 0;
    data_104f6498 = data_1017908c;
    data_104f649c = data_10179090;
    data_104f64a0 = 0x8004efu;
}
