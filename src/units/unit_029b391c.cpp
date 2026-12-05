#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029b3650(void* p) { return false; }

extern "C" bool fn_029b3658(void* p) { return false; }

extern "C" bool fn_029b3664(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_10179e10[];

extern "C" void* fn_029b3670(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    fn_030ff6a0(storage, arg);
    *(const void**)((char*)storage + 16) = data_10179e10;
    *(unsigned*)((char*)storage + 20) = 0;
    *(unsigned*)((char*)storage + 24) = 0;
    *(unsigned*)((char*)storage + 28) = -1;
    *(unsigned*)((char*)storage + 32) = -1;
    return storage;
}

extern "C" void fn_029b36ec(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned char data_10179de8[];

extern "C" unsigned char data_10179df4[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ff774(void*, void*, void*);

extern "C" void fn_030ff810(void*, void*, const SafeString*);

extern "C" void fn_029b38a8(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10179de8;
        fn_030ff774(self, (char*)self + 20, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10179df4;
    }
    fn_030ff810(self, (char*)self + 24, &key);
}

extern "C" unsigned data_104f6728;

extern "C" float data_104f672c;

extern "C" float data_104f6730;

extern "C" unsigned data_104f6734;

extern "C" const float data_10179e08;

extern "C" const float data_10179e0c;

extern "C" void fn_029b391c() {
    data_104f6728 = 0;
    data_104f672c = data_10179e08;
    data_104f6730 = data_10179e0c;
    data_104f6734 = 0x8004efu;
}
