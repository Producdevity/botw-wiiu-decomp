#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029d6f0c(void* p) { return false; }

extern "C" bool fn_029d6f14(void* p) { return false; }

extern "C" bool fn_029d6f20(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_1018164c[];

extern "C" void* fn_029d6f2c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = data_1018164c;
    *(unsigned*)((char*)storage + 20) = 0;
    *(unsigned char*)((char*)storage + 24) = 1;
    return storage;
}

extern "C" void fn_029d6fa0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029d6fb4(void* p) { return true; }

extern "C" void fn_030ff810(void*, void*, const SafeString*);

extern "C" unsigned char data_10181638[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_029d7180(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10181638;
    }
    fn_030ff810(self, (char*)self + 20, &key);
}

extern "C" unsigned data_104f9e84;

extern "C" float data_104f9e88;

extern "C" float data_104f9e8c;

extern "C" unsigned data_104f9e90;

extern "C" const float data_10181644;

extern "C" const float data_10181648;

extern "C" void fn_029d71c0() {
    data_104f9e84 = 0;
    data_104f9e88 = data_10181644;
    data_104f9e8c = data_10181648;
    data_104f9e90 = 0x8004efu;
}
