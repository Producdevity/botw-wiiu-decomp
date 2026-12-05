#include "botw/teardown.h"

extern "C" bool fn_029d04ac(void* p) { return false; }

extern "C" bool fn_029d04b4(void* p) { return false; }

extern "C" bool fn_029d04c0(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_1017fa60[];

extern "C" void* fn_029d04cc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    fn_030ff6a0(storage, arg);
    *(const void**)((char*)storage + 16) = data_1017fa60;
    return storage;
}

extern "C" void fn_029d0530(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029d0544(void* p) { return true; }

extern "C" unsigned data_104f9334;

extern "C" float data_104f9338;

extern "C" float data_104f933c;

extern "C" unsigned data_104f9340;

extern "C" const float data_1017fa58;

extern "C" const float data_1017fa5c;

extern "C" void fn_029d0580() {
    data_104f9334 = 0;
    data_104f9338 = data_1017fa58;
    data_104f933c = data_1017fa5c;
    data_104f9340 = 0x8004efu;
}
