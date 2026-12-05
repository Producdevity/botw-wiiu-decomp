#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029ad190(void* p) { return false; }

extern "C" bool fn_029ad198(void* p) { return false; }

extern "C" bool fn_029ad1a4(void* p) { return true; }

extern "C" void* fn_029ad1b0(void* p) { return (char*)p + 24; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_10178750[];

extern "C" void* fn_029ad1b8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = data_10178750;
    *(unsigned*)((char*)storage + 20) = 0;
    *(unsigned*)((char*)storage + 24) = 0;
    return storage;
}

extern "C" void fn_029ad228(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029ad23c(void* p) { return true; }

extern "C" unsigned char data_10178734[];

extern "C" unsigned char data_1017873c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ff774(void*, void*, void*);

extern "C" void fn_030ff810(void*, void*, const SafeString*);

extern "C" void fn_029ad33c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10178734;
        fn_030ff774(self, (char*)self + 20, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017873c;
    }
    fn_030ff810(self, (char*)self + 24, &key);
}

extern "C" unsigned data_104f6250;

extern "C" float data_104f6254;

extern "C" float data_104f6258;

extern "C" unsigned data_104f625c;

extern "C" const float data_10178748;

extern "C" const float data_1017874c;

extern "C" void fn_029ad3b0() {
    data_104f6250 = 0;
    data_104f6254 = data_10178748;
    data_104f6258 = data_1017874c;
    data_104f625c = 0x8004efu;
}
