#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029c7370(void* p) { return false; }

extern "C" bool fn_029c7378(void* p) { return false; }

extern "C" bool fn_029c7384(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_1017dddc[];

extern "C" void* fn_029c7390(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = data_1017dddc;
    *(unsigned*)((char*)storage + 20) = 0;
    *(unsigned*)((char*)storage + 24) = 0;
    return storage;
}

extern "C" void fn_029c7400(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int fn_029c7414() { return 1; }

extern "C" unsigned char data_1017ddb4[];

extern "C" unsigned char data_1017ddc0[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ff810(void*, void*, const SafeString*);

extern "C" void fn_030ff7a8(void*, void*, void*);

extern "C" void fn_029c7614(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017ddb4;
        fn_030ff810(self, (char*)self + 24, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017ddc0;
    }
    fn_030ff7a8(self, (char*)self + 20, &key);
}
