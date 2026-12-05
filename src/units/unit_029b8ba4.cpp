#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029b8a3c(void* p) { return false; }

extern "C" bool fn_029b8a44(void* p) { return false; }

extern "C" bool fn_029b8a50(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_1017b750[];

extern "C" void* fn_029b8a5c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = data_1017b750;
    *(unsigned*)((char*)storage + 20) = 0;
    *(unsigned*)((char*)storage + 24) = 0;
    return storage;
}

extern "C" void fn_029b8acc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029b8ae0(void* p) { return true; }

extern "C" unsigned char data_1017b734[];

extern "C" unsigned char data_1017b73c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ff774(void*, void*, void*);

extern "C" void fn_030ff810(void*, void*, const SafeString*);

extern "C" void fn_029b8b30(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017b734;
        fn_030ff774(self, (char*)self + 20, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017b73c;
    }
    fn_030ff810(self, (char*)self + 24, &key);
}

extern "C" unsigned data_104f703c;

extern "C" float data_104f7040;

extern "C" float data_104f7044;

extern "C" unsigned data_104f7048;

extern "C" const float data_1017b748;

extern "C" const float data_1017b74c;

extern "C" void fn_029b8ba4() {
    data_104f703c = 0;
    data_104f7040 = data_1017b748;
    data_104f7044 = data_1017b74c;
    data_104f7048 = 0x8004efu;
}
