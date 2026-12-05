#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029c2dac(void* p) { return false; }

extern "C" bool fn_029c2db4(void* p) { return false; }

extern "C" bool fn_029c2dc0(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_1017d144[];

extern "C" void* fn_029c2dcc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = data_1017d144;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_029c2e38(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029c2e4c(void* p) { return true; }

extern "C" void fn_029c2e54(void* object) { *(unsigned char*)(*(char**)((char*)object + 20)) = 1; }

extern "C" void fn_029c2e68(void* object) { *(unsigned char*)(*(char**)((char*)object + 20)) = 0; }

extern "C" void fn_030ff8e4(void*, void*, void*);

extern "C" unsigned char data_1017d128[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_029c2e78(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017d128;
    }
    fn_030ff8e4(self, (char*)self + 20, &key);
}

extern "C" bool fn_029c2eb8(void* p) { return false; }

extern "C" bool fn_029c2ec0(void* p) { return false; }

extern "C" bool fn_029c2ecc(void* p) { return true; }

extern "C" void fn_029c2fc4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_030ff810(void*, void*, const SafeString*);

extern "C" unsigned char data_1017d234[];

extern "C" void fn_029c36d8(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017d234;
    }
    fn_030ff810(self, (char*)self + 20, &key);
}

extern "C" bool fn_029c39b8(void* p) { return false; }

extern "C" bool fn_029c39c0(void* p) { return false; }

extern "C" bool fn_029c39cc(void* p) { return true; }
