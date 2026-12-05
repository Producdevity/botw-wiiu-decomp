#include "botw/teardown.h"

extern "C" bool fn_029b6fd8(void* p) { return false; }

extern "C" bool fn_029b6fe0(void* p) { return false; }

extern "C" bool fn_029b6fec(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_1017b0a4[];

extern "C" void* fn_029b6ff8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_030ff6a0(storage, arg);
    *(const void**)((char*)storage + 16) = data_1017b0a4;
    return storage;
}

extern "C" void fn_029b705c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029b7070(void* p) { return true; }

extern "C" void fn_029b7078(void* self) {
    char* a = *reinterpret_cast<char**>(self);
    char* b = *reinterpret_cast<char**>(a + 944);
    if (b) {
        *reinterpret_cast<unsigned int*>(b + 16) |= 2;
    }
}

extern "C" void fn_029b709c(void* self) {
    char* a = *reinterpret_cast<char**>(self);
    char* b = *reinterpret_cast<char**>(a + 944);
    if (b) {
        *reinterpret_cast<unsigned int*>(b + 16) &= ~2;
    }
}

extern "C" unsigned data_104f6c08;

extern "C" float data_104f6c0c;

extern "C" float data_104f6c10;

extern "C" unsigned data_104f6c14;

extern "C" const float data_1017b09c;

extern "C" const float data_1017b0a0;

extern "C" void fn_029b70c0() {
    data_104f6c08 = 0;
    data_104f6c0c = data_1017b09c;
    data_104f6c10 = data_1017b0a0;
    data_104f6c14 = 0x8004efu;
}
