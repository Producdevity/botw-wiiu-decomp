#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029da144(void* p) { return false; }

extern "C" bool fn_029da14c(void* p) { return false; }

extern "C" bool fn_029da158(void* p) { return true; }

extern "C" int data_101822e8;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_029da164(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = &data_101822e8;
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

extern "C" void fn_029da1f8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029da20c(void* p) { return true; }

extern "C" void fn_030ff740(void*, void*, const SafeString*);

extern "C" unsigned char data_101822d0[];

extern "C" void fn_029da25c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101822d0;
    }
    fn_030ff740(self, (char*)self + 20, &key);
}

extern "C" unsigned data_104fa478;

extern "C" float data_104fa47c;

extern "C" float data_104fa480;

extern "C" unsigned data_104fa484;

extern "C" const float data_101822e0;

extern "C" const float data_101822e4;

extern "C" void fn_029da29c() {
    data_104fa478 = 0;
    data_104fa47c = data_101822e0;
    data_104fa480 = data_101822e4;
    data_104fa484 = 0x8004efu;
}
