#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029c1230(void* p) { return false; }

extern "C" bool fn_029c1238(void* p) { return false; }

extern "C" bool fn_029c1244(void* p) { return true; }

extern "C" unsigned char data_1017ce80[];

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_029c1250(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = data_1017ce80;
    void* member = (char*)storage + 20;
    if (!member)
        member = fn_0308e578(8);
    if (member) {
        int offset = 0;
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + offset) = data_10263a00;
    }
    *(unsigned*)((char*)storage + 28) = 0;
    return storage;
}

extern "C" void fn_029c12ec(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_030ff740(void*, void*, const SafeString*);

extern "C" unsigned char data_1017ce68[];

extern "C" void fn_029c15e4(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017ce68;
    }
    fn_030ff740(self, (char*)self + 20, &key);
}

extern "C" unsigned data_104f7c74;

extern "C" float data_104f7c78;

extern "C" float data_104f7c7c;

extern "C" unsigned data_104f7c80;

extern "C" const float data_1017ce78;

extern "C" const float data_1017ce7c;

extern "C" void fn_029c1624() {
    data_104f7c74 = 0;
    data_104f7c78 = data_1017ce78;
    data_104f7c7c = data_1017ce7c;
    data_104f7c80 = 0x8004efu;
}
