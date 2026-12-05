#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029b04e0(void* p) { return false; }

extern "C" bool fn_029b04e8(void* p) { return false; }

extern "C" bool fn_029b04f0(void* p) { return true; }

extern "C" bool fn_029b04fc(void* p) { return true; }

extern "C" void fn_029b0510(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_10179330[];

extern "C" void* fn_029b0524(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = data_10179330;
    *(unsigned*)((char*)storage + 20) = 0;
    *(unsigned char*)((char*)storage + 24) = 0;
    return storage;
}

extern "C" void fn_029b0594(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int fn_029b05a8(void* object) {
    *(unsigned char*)((char*)object + 24) = 0;
    return 1;
}

extern "C" void fn_030ff774(void*, void*, void*);

extern "C" unsigned char data_1017931c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_029b06d0(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017931c;
    }
    fn_030ff774(self, (char*)self + 20, &key);
}

extern "C" unsigned data_104f64d4;

extern "C" float data_104f64d8;

extern "C" float data_104f64dc;

extern "C" unsigned data_104f64e0;

extern "C" const float data_10179328;

extern "C" const float data_1017932c;

extern "C" void fn_029b0748() {
    data_104f64d4 = 0;
    data_104f64d8 = data_10179328;
    data_104f64dc = data_1017932c;
    data_104f64e0 = 0x8004efu;
}
