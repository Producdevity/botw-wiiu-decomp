#include "botw/teardown.h"

extern "C" bool fn_029d4dc8(void* p) { return false; }

extern "C" bool fn_029d4dd0(void* p) { return false; }

extern "C" bool fn_029d4ddc(void* p) { return true; }

extern "C" bool fn_029d4f2c(void* p) { return false; }

extern "C" bool fn_029d4f34(void* p) { return false; }

extern "C" bool fn_029d4f40(void* p) { return true; }

extern "C" void* fn_029d4f4c(void* p) { return (char*)p + 24; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_029d4de8(void*, const void*);

extern "C" unsigned char data_10180c7c[];

extern "C" void* fn_029d4f54(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(44);
        if (!storage)
            return storage;
    }
    fn_029d4de8(storage, arg);
    *(const void**)((char*)storage + 16) = data_10180c7c;
    return storage;
}

extern "C" void fn_029d4e90(void* object, unsigned flags);

extern "C" void fn_029d4fb8(void* object, unsigned flags) {
    teardown::destroy<fn_029d4e90, 0, 0>(object, flags);
}
