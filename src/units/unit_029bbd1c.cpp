#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029bbb44(void* p) { return false; }

extern "C" bool fn_029bbb4c(void* p) { return false; }

extern "C" bool fn_029bbb58(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_1017c0d4[];

extern "C" void* fn_029bbb64(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = data_1017c0d4;
    *(unsigned*)((char*)storage + 20) = 0;
    *(unsigned char*)((char*)storage + 24) = 0;
    return storage;
}

extern "C" void fn_029bbbd4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029bbbe8(void* p) { return true; }

extern "C" void fn_030ff810(void*, void*, const SafeString*);

extern "C" unsigned char data_1017c0c4[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_029bbcdc(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017c0c4;
    }
    fn_030ff810(self, (char*)self + 20, &key);
}

extern "C" unsigned data_104f76ac;

extern "C" float data_104f76b0;

extern "C" float data_104f76b4;

extern "C" unsigned data_104f76b8;

extern "C" const float data_1017c0cc;

extern "C" const float data_1017c0d0;

extern "C" void fn_029bbd1c() {
    data_104f76ac = 0;
    data_104f76b0 = data_1017c0cc;
    data_104f76b4 = data_1017c0d0;
    data_104f76b8 = 0x8004efu;
}
