#include "botw/teardown.h"

extern "C" unsigned char data_10549fec[];

extern "C" void* fn_029dec74() { return data_10549fec; }

extern "C" void* fn_029dec80() { return data_10549fec; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_1018340c[];

extern "C" void* fn_029dec8c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_030ff6a0(storage, arg);
    *(const void**)((char*)storage + 16) = data_1018340c;
    return storage;
}

extern "C" void fn_029decf0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029ded04(void* p) { return true; }

extern "C" void fn_029ded0c(void* self) {
    char* a = *reinterpret_cast<char**>(self);
    char* b = *reinterpret_cast<char**>(a + 908);
    if (b) {
        *reinterpret_cast<unsigned char*>(b + 620) |= 16;
    }
}

extern "C" unsigned data_104fa9fc;

extern "C" float data_104faa00;

extern "C" float data_104faa04;

extern "C" unsigned data_104faa08;

extern "C" const float data_10183404;

extern "C" const float data_10183408;

extern "C" void fn_029ded54() {
    data_104fa9fc = 0;
    data_104faa00 = data_10183404;
    data_104faa04 = data_10183408;
    data_104faa08 = 0x8004efu;
}
