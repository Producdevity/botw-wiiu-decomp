#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_10183cc0[];

extern "C" void* fn_029e1c7c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = data_10183cc0;
    *(unsigned*)((char*)storage + 20) = 0;
    *(unsigned*)((char*)storage + 24) = 0;
    return storage;
}

extern "C" void fn_029e1cec(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029e1d00(void* p) { return true; }

extern "C" unsigned char data_10183ca4[];

extern "C" unsigned char data_10183cac[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ff774(void*, void*, void*);

extern "C" void fn_029e1dcc(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10183ca4;
        fn_030ff774(self, (char*)self + 20, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10183cac;
    }
    fn_030ff774(self, (char*)self + 24, &key);
}

extern "C" unsigned data_104fb35c;

extern "C" float data_104fb360;

extern "C" float data_104fb364;

extern "C" unsigned data_104fb368;

extern "C" const float data_10183cb8;

extern "C" const float data_10183cbc;

extern "C" void fn_029e1e40() {
    data_104fb35c = 0;
    data_104fb360 = data_10183cb8;
    data_104fb364 = data_10183cbc;
    data_104fb368 = 0x8004efu;
}
