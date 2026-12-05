#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029c0840(void* p) { return false; }

extern "C" bool fn_029c0848(void* p) { return false; }

extern "C" bool fn_029c0854(void* p) { return true; }

extern "C" unsigned char data_1017cc60[];

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_029c0860(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = data_1017cc60;
    void* member = (char*)storage + 20;
    if (!member)
        member = fn_0308e578(8);
    if (member) {
        int offset = 0;
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + offset) = data_10263a00;
    }
    *(unsigned char*)((char*)storage + 28) = 0;
    return storage;
}

extern "C" void fn_029c08fc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_030ff740(void*, void*, const SafeString*);

extern "C" unsigned char data_1017cc48[];

extern "C" void fn_029c0b54(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017cc48;
    }
    fn_030ff740(self, (char*)self + 20, &key);
}
