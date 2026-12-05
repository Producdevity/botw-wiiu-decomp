#include "botw/safe_string.h"

extern "C" bool fn_029da664(void* p) { return false; }

extern "C" bool fn_029da66c(void* p) { return false; }

extern "C" bool fn_029da678(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_101824d8[];

extern "C" void* fn_029da684(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = data_101824d8;
    *(unsigned*)((char*)storage + 20) = 0;
    *(unsigned*)((char*)storage + 24) = 0;
    return storage;
}

extern "C" unsigned char data_101824b4[];

extern "C" unsigned char data_101824ac[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ff774(void*, void*, void*);

extern "C" void fn_030ff7a8(void*, void*, void*);

extern "C" void fn_029da8f8(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101824b4;
        fn_030ff774(self, (char*)self + 20, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101824ac;
    }
    fn_030ff7a8(self, (char*)self + 24, &key);
}
