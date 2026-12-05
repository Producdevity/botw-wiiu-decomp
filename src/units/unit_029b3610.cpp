#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029b34f0(void* p) { return false; }

extern "C" bool fn_029b34f8(void* p) { return false; }

extern "C" bool fn_029b3504(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_10179d48[];

extern "C" void* fn_029b3510(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = data_10179d48;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_029b357c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029b3590(void* p) { return true; }

extern "C" void fn_030ff774(void*, void*, void*);

extern "C" unsigned char data_10179d3c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_029b35d0(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10179d3c;
    }
    fn_030ff774(self, (char*)self + 20, &key);
}

extern "C" unsigned data_104f6718;

extern "C" float data_104f671c;

extern "C" float data_104f6720;

extern "C" unsigned data_104f6724;

extern "C" const float data_10179d40;

extern "C" const float data_10179d44;

extern "C" void fn_029b3610() {
    data_104f6718 = 0;
    data_104f671c = data_10179d40;
    data_104f6720 = data_10179d44;
    data_104f6724 = 0x8004efu;
}
