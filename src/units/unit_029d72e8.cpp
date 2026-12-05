#include "botw/teardown.h"

extern "C" bool fn_029d7200(void* p) { return false; }

extern "C" bool fn_029d7208(void* p) { return false; }

extern "C" bool fn_029d7214(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_101816d4[];

extern "C" void* fn_029d7220(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_030ff6a0(storage, arg);
    *(const void**)((char*)storage + 16) = data_101816d4;
    return storage;
}

extern "C" void fn_029d7284(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029d7298(void* p) { return true; }

extern "C" void fn_029d72a0(void* self) {
    char* a = *reinterpret_cast<char**>(self);
    char* b = *reinterpret_cast<char**>(a + 944);
    if (b) {
        *reinterpret_cast<unsigned int*>(b + 16) |= 64;
    }
}

extern "C" void fn_029d72c4(void* self) {
    char* a = *reinterpret_cast<char**>(self);
    char* b = *reinterpret_cast<char**>(a + 944);
    if (b) {
        *reinterpret_cast<unsigned int*>(b + 16) &= ~64;
    }
}

extern "C" unsigned data_104f9e94;

extern "C" float data_104f9e98;

extern "C" float data_104f9e9c;

extern "C" unsigned data_104f9ea0;

extern "C" const float data_101816cc;

extern "C" const float data_101816d0;

extern "C" void fn_029d72e8() {
    data_104f9e94 = 0;
    data_104f9e98 = data_101816cc;
    data_104f9e9c = data_101816d0;
    data_104f9ea0 = 0x8004efu;
}
