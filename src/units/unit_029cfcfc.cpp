#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029cfadc(void* p) { return false; }

extern "C" bool fn_029cfae4(void* p) { return false; }

extern "C" bool fn_029cfaec(void* p) { return true; }

extern "C" bool fn_029cfaf8(void* p) { return true; }

extern "C" void fn_029cfb04(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_1017f7b8[];

extern "C" void* fn_029cfb1c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = data_1017f7b8;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_029cfb88(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029cfb9c(void* p) { return true; }

extern "C" void fn_030ff7a8(void*, void*, void*);

extern "C" unsigned char data_1017f7a8[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_029cfcbc(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017f7a8;
    }
    fn_030ff7a8(self, (char*)self + 20, &key);
}

extern "C" unsigned data_104f9304;

extern "C" float data_104f9308;

extern "C" float data_104f930c;

extern "C" unsigned data_104f9310;

extern "C" const float data_1017f7b0;

extern "C" const float data_1017f7b4;

extern "C" void fn_029cfcfc() {
    data_104f9304 = 0;
    data_104f9308 = data_1017f7b0;
    data_104f930c = data_1017f7b4;
    data_104f9310 = 0x8004efu;
}
