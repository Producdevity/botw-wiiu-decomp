#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029c4f64(void* p) { return false; }

extern "C" bool fn_029c4f6c(void* p) { return false; }

extern "C" bool fn_029c4f78(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_1017d790[];

extern "C" void* fn_029c4f84(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = data_1017d790;
    *(unsigned*)((char*)storage + 20) = 0;
    *(unsigned*)((char*)storage + 24) = 0;
    return storage;
}

extern "C" void fn_029c4ff4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029c5008(void* p) { return true; }

extern "C" unsigned char data_1017d760[];

extern "C" unsigned char data_1017d770[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ff7a8(void*, void*, void*);

extern "C" void fn_030ff92c(void*, void*, void*);

extern "C" void fn_029c5150(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017d760;
        fn_030ff7a8(self, (char*)self + 20, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017d770;
    }
    fn_030ff92c(self, (char*)self + 24, &key);
}

extern "C" unsigned data_104f7f34;

extern "C" float data_104f7f38;

extern "C" float data_104f7f3c;

extern "C" unsigned data_104f7f40;

extern "C" const float data_1017d788;

extern "C" const float data_1017d78c;

extern "C" void fn_029c51c4() {
    data_104f7f34 = 0;
    data_104f7f38 = data_1017d788;
    data_104f7f3c = data_1017d78c;
    data_104f7f40 = 0x8004efu;
}
