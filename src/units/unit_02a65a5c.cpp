#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_02a657c4(void* p) { return false; }

extern "C" bool fn_02a657cc(void* p) { return false; }

extern "C" bool fn_02a657d4(void* p) { return true; }

extern "C" bool fn_02a657e4(void* p) { return true; }

extern "C" int data_10191394;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0314b124(void*, const void*);

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02a657f0(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0314b124(storage, a);
    *(const void**)((char*)storage + 12) = &data_10191394;
    void* member = (char*)storage + 16;
    if (!member) {
        member = fn_0308e578(8);
        if (!member)
            return storage;
    }
    {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a65884(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void fn_0314b1c8(void*, void*, void*);

extern "C" unsigned char data_10191378[];

extern "C" void fn_02a65a1c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10191378;
    }
    fn_0314b1c8(self, (char*)self + 16, &key);
}
