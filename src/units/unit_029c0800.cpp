#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029c0330(void* p) { return false; }

extern "C" bool fn_029c0338(void* p) { return false; }

extern "C" bool fn_029c0344(void* p) { return true; }

extern "C" int data_1017cbb0;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_029e4774(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_029c0350(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(68);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_029e4774(storage, a);
    *(const void**)((char*)storage + 16) = &data_1017cbb0;
    void* member = (char*)storage + 60;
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

extern "C" void fn_029e47d8(void* object, unsigned flags);

extern "C" void fn_029c03e4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_029e47d8, 0, 0>(object, release_flags);
}

typedef int s32;

extern "C" void fn_029e48ec(void*);

extern "C" void fn_030ff740(void*, void*, const SafeString*);

extern "C" s32 data_1017cba0;

extern "C" void fn_029c07a0(void* object) {
    SafeString sp;

    fn_029e48ec(object);
    sp.vtable = &data_10263910;
    sp.string = (const char*)&data_1017cba0;
    fn_030ff740(object, (char*)object + 0x3C, &sp);
}
