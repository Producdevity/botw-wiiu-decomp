#include "botw/teardown.h"

extern "C" bool fn_029c3e68(void* p) { return false; }

extern "C" bool fn_029c3e70(void* p) { return false; }

extern "C" bool fn_029c3e7c(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_1017d40c[];

extern "C" void* fn_029c3e88(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_030ff6a0(storage, arg);
    *(const void**)((char*)storage + 16) = data_1017d40c;
    return storage;
}

extern "C" void fn_029c3eec(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029c3f00(void* p) { return true; }

extern "C" unsigned data_104f7e6c;

extern "C" float data_104f7e70;

extern "C" float data_104f7e74;

extern "C" unsigned data_104f7e78;

extern "C" const float data_1017d404;

extern "C" const float data_1017d408;

extern "C" void fn_029c4158() {
    data_104f7e6c = 0;
    data_104f7e70 = data_1017d404;
    data_104f7e74 = data_1017d408;
    data_104f7e78 = 0x8004efu;
}
