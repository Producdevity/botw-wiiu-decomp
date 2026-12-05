#include "botw/teardown.h"

extern "C" bool fn_029c9458(void* p) { return false; }

extern "C" bool fn_029c9460(void* p) { return false; }

extern "C" bool fn_029c9468(void* p) { return true; }

extern "C" bool fn_029c9474(void* p) { return true; }

extern "C" float fn_029c9480(void* p) { return *(float*)(*(char**)((char*)p + 20) + 0); }

extern "C" void fn_029c948c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_1017e4b0[];

extern "C" void* fn_029c94a0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_030ff6a0(storage, arg);
    *(const void**)((char*)storage + 16) = data_1017e4b0;
    return storage;
}

extern "C" void fn_029c9504(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029c9518(void* p) { return true; }

extern "C" unsigned data_104f8618;

extern "C" float data_104f861c;

extern "C" float data_104f8620;

extern "C" unsigned data_104f8624;

extern "C" const float data_1017e4a8;

extern "C" const float data_1017e4ac;

extern "C" void fn_029c95f0() {
    data_104f8618 = 0;
    data_104f861c = data_1017e4a8;
    data_104f8620 = data_1017e4ac;
    data_104f8624 = 0x8004efu;
}
