#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029b1cec(void* p) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_10179704[];

extern "C" void* fn_029b1d90(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = data_10179704;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_029b1dfc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029b1e10(void* p) { return true; }

extern "C" void fn_030ff774(void*, void*, void*);

extern "C" unsigned char data_101796f0[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_029b1edc(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101796f0;
    }
    fn_030ff774(self, (char*)self + 20, &key);
}

extern "C" unsigned data_104f6670;

extern "C" float data_104f6674;

extern "C" float data_104f6678;

extern "C" unsigned data_104f667c;

extern "C" const float data_101796fc;

extern "C" const float data_10179700;

extern "C" void fn_029b1f1c() {
    data_104f6670 = 0;
    data_104f6674 = data_101796fc;
    data_104f6678 = data_10179700;
    data_104f667c = 0x8004efu;
}
