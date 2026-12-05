#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_101846f4[];

extern "C" void* fn_029e50a0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = data_101846f4;
    *(unsigned*)((char*)storage + 20) = 0;
    *(unsigned*)((char*)storage + 24) = 0;
    return storage;
}

extern "C" void fn_029e5110(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029e5124(void* p) { return true; }

extern "C" unsigned char data_101846d8[];

extern "C" unsigned char data_101846d0[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ff774(void*, void*, void*);

extern "C" void fn_030ff810(void*, void*, const SafeString*);

extern "C" void fn_029e51f8(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101846d8;
        fn_030ff774(self, (char*)self + 20, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101846d0;
    }
    fn_030ff810(self, (char*)self + 24, &key);
}
