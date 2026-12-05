#include "botw/teardown.h"

extern "C" bool fn_029b9380(void* p) { return false; }

extern "C" bool fn_029b9388(void* p) { return false; }

extern "C" bool fn_029b9394(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_1017b920[];

extern "C" void* fn_029b93a0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = data_1017b920;
    *(unsigned char*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_029b940c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029b9420(void* p) { return true; }

extern "C" void fn_029b9428(void* p) { *((unsigned char*)p + 20) = 0; }

extern "C" unsigned data_104f70c8;

extern "C" float data_104f70cc;

extern "C" float data_104f70d0;

extern "C" unsigned data_104f70d4;

extern "C" const float data_1017b918;

extern "C" const float data_1017b91c;

extern "C" void fn_029b94b8() {
    data_104f70c8 = 0;
    data_104f70cc = data_1017b918;
    data_104f70d0 = data_1017b91c;
    data_104f70d4 = 0x8004efu;
}
