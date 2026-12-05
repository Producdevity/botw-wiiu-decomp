#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" int data_1017cb18;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_029c0130(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = &data_1017cb18;
    void* member = (char*)storage + 20;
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

extern "C" void fn_029c01c4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029c01d8(void* p) { return true; }

extern "C" int fn_029c01e4(void*);

extern "C" void fn_0383ec68(void*, int, int, void*);

extern "C" void fn_029c0270(void** object) {
    if (fn_029c01e4(object) != 0) {
        fn_0383ec68(*object, 0x19, 1, 0);
    }
}

extern "C" void fn_030ff740(void*, void*, const SafeString*);

extern "C" unsigned char data_1017cb04[];

extern "C" void fn_029c02bc(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017cb04;
    }
    fn_030ff740(self, (char*)self + 20, &key);
}
