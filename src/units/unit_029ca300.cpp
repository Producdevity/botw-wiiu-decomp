#include "botw/teardown.h"

extern "C" bool fn_029ca1fc(void* p) { return false; }

extern "C" bool fn_029ca204(void* p) { return false; }

extern "C" bool fn_029ca210(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_1017e834[];

extern "C" void* fn_029ca21c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_030ff6a0(storage, arg);
    *(const void**)((char*)storage + 16) = data_1017e834;
    return storage;
}

extern "C" void fn_029ca280(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029ca294(void* p) { return true; }

extern "C" void fn_029ca29c(void* self) {
    char* a = *reinterpret_cast<char**>(self);
    char* b = *reinterpret_cast<char**>(a + 944);
    if (b) {
        *reinterpret_cast<unsigned int*>(b + 20) &= ~0x2000000;
    }
}

extern "C" void fn_029ca2bc(void* self) {
    char* a = *reinterpret_cast<char**>(self);
    char* b = *reinterpret_cast<char**>(a + 944);
    if (b) {
        *reinterpret_cast<unsigned int*>(b + 20) &= ~0x2000000;
    }
}

extern "C" void fn_029ca2dc(void* self) {
    char* a = *reinterpret_cast<char**>(self);
    char* b = *reinterpret_cast<char**>(a + 944);
    if (b) {
        *reinterpret_cast<unsigned int*>(b + 20) |= 0x2000000;
    }
}

extern "C" unsigned data_104f87b0;

extern "C" float data_104f87b4;

extern "C" float data_104f87b8;

extern "C" unsigned data_104f87bc;

extern "C" const float data_1017e82c;

extern "C" const float data_1017e830;

extern "C" void fn_029ca300() {
    data_104f87b0 = 0;
    data_104f87b4 = data_1017e82c;
    data_104f87b8 = data_1017e830;
    data_104f87bc = 0x8004efu;
}
