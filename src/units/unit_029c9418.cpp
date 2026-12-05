#include "botw/teardown.h"

extern "C" bool fn_029c92e4(void* p) { return false; }

extern "C" bool fn_029c92ec(void* p) { return false; }

extern "C" bool fn_029c92f4(void* p) { return true; }

extern "C" bool fn_029c9300(void* p) { return true; }

extern "C" void fn_029c930c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" float fn_029c9324(void* p) { return *(float*)(*(char**)((char*)p + 20) + 0); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_029c9130(void*, const void*);

extern "C" unsigned char data_1017e41c[];

extern "C" void* fn_029c9330(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_029c9130(storage, a);
    *(const void**)((char*)storage + 16) = data_1017e41c;
    *(unsigned char*)((char*)storage + 32) = 0;
    return storage;
}

extern "C" void fn_029c939c(void* p) { *((unsigned char*)p + 32) = 0; }

extern "C" unsigned data_104f8608;

extern "C" float data_104f860c;

extern "C" float data_104f8610;

extern "C" unsigned data_104f8614;

extern "C" const float data_1017e414;

extern "C" const float data_1017e418;

extern "C" void fn_029c9418() {
    data_104f8608 = 0;
    data_104f860c = data_1017e414;
    data_104f8610 = data_1017e418;
    data_104f8614 = 0x8004efu;
}
