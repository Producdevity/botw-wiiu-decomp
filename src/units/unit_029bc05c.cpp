#include "botw/teardown.h"

extern "C" bool fn_029bbd5c(void* p) { return false; }

extern "C" bool fn_029bbd64(void* p) { return false; }

extern "C" bool fn_029bbd70(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_1017c15c[];

extern "C" void* fn_029bbd7c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    fn_030ff6a0(storage, arg);
    *(const void**)((char*)storage + 16) = data_1017c15c;
    *(unsigned char*)((char*)storage + 20) = 0;
    *(unsigned char*)((char*)storage + 21) = 0;
    *(unsigned char*)((char*)storage + 22) = 0;
    *(unsigned char*)((char*)storage + 23) = 0;
    return storage;
}

extern "C" void fn_029bbdf4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029bbe08(void* p) { return true; }

extern "C" unsigned data_104f76bc;

extern "C" float data_104f76c0;

extern "C" float data_104f76c4;

extern "C" unsigned data_104f76c8;

extern "C" const float data_1017c154;

extern "C" const float data_1017c158;

extern "C" void fn_029bc05c() {
    data_104f76bc = 0;
    data_104f76c0 = data_1017c154;
    data_104f76c4 = data_1017c158;
    data_104f76c8 = 0x8004efu;
}
