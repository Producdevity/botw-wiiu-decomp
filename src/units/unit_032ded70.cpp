#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_102ab00c[];

extern "C" void* fn_032dea64(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = data_102ab00c;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_032dead0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_032deae4(void* p) { return true; }

extern "C" void fn_030ff774(void*, void*, void*);

extern "C" unsigned char data_102aaff4[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_032ded30(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_102aaff4;
    }
    fn_030ff774(self, (char*)self + 20, &key);
}

extern "C" unsigned data_1054d4dc;

extern "C" float data_1054d4e0;

extern "C" float data_1054d4e4;

extern "C" unsigned data_1054d4e8;

extern "C" const float data_102ab004;

extern "C" const float data_102ab008;

extern "C" void fn_032ded70() {
    data_1054d4dc = 0;
    data_1054d4e0 = data_102ab004;
    data_1054d4e4 = data_102ab008;
    data_1054d4e8 = 0x8004efu;
}
