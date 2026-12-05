#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029b32a8(void* p) { return false; }

extern "C" bool fn_029b32b0(void* p) { return false; }

extern "C" bool fn_029b32c4(void* p) { return true; }

extern "C" void fn_029b32d0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_10179cb8[];

extern "C" void* fn_029b3338(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = data_10179cb8;
    *(unsigned*)((char*)storage + 20) = 0;
    *(unsigned*)((char*)storage + 24) = 0;
    return storage;
}

extern "C" void fn_029b33a8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029b33bc(void* p) { return true; }

extern "C" unsigned char data_10179c90[];

extern "C" unsigned char data_10179ca4[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ff7a8(void*, void*, void*);

extern "C" void fn_030ff810(void*, void*, const SafeString*);

extern "C" void fn_029b343c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10179c90;
        fn_030ff7a8(self, (char*)self + 20, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10179ca4;
    }
    fn_030ff810(self, (char*)self + 24, &key);
}

extern "C" unsigned data_104f6708;

extern "C" float data_104f670c;

extern "C" float data_104f6710;

extern "C" unsigned data_104f6714;

extern "C" const float data_10179cb0;

extern "C" const float data_10179cb4;

extern "C" void fn_029b34b0() {
    data_104f6708 = 0;
    data_104f670c = data_10179cb0;
    data_104f6710 = data_10179cb4;
    data_104f6714 = 0x8004efu;
}
