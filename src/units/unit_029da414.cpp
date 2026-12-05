#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029da2dc(void* p) { return false; }

extern "C" bool fn_029da2e4(void* p) { return false; }

extern "C" bool fn_029da2f0(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_1018237c[];

extern "C" void* fn_029da2fc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = data_1018237c;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_029da368(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029da37c(void* p) { return true; }

extern "C" void fn_030ff7a8(void*, void*, void*);

extern "C" unsigned char data_10182368[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_029da3d4(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10182368;
    }
    fn_030ff7a8(self, (char*)self + 20, &key);
}

extern "C" unsigned data_104fa488;

extern "C" float data_104fa48c;

extern "C" float data_104fa490;

extern "C" unsigned data_104fa494;

extern "C" const float data_10182374;

extern "C" const float data_10182378;

extern "C" void fn_029da414() {
    data_104fa488 = 0;
    data_104fa48c = data_10182374;
    data_104fa490 = data_10182378;
    data_104fa494 = 0x8004efu;
}
