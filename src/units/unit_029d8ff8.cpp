#include "botw/safe_string.h"

extern "C" bool fn_029d89f0(void* p) { return false; }

extern "C" bool fn_029d89f8(void* p) { return false; }

extern "C" bool fn_029d8a04(void* p) { return true; }

extern "C" void* fn_029d8a10(void* p) { return (char*)p + 24; }

extern "C" unsigned char data_10181dc4[];

extern "C" unsigned char data_10181db4[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_029d4d34(void*);

extern "C" void fn_030ff774(void*, void*, void*);

extern "C" void fn_029d8bf0(void* self) {
    SafeString key;
    if (true) {
        fn_029d4d34(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10181dc4;
        fn_030ff774(self, (char*)self + 24, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10181db4;
    }
    fn_030ff774(self, (char*)self + 28, &key);
}

extern "C" bool fn_029d8c6c(void* p) { return false; }

extern "C" bool fn_029d8c74(void* p) { return false; }

extern "C" bool fn_029d8c80(void* p) { return true; }

extern "C" void* fn_029d8c8c(void* p) { return (char*)p + 32; }

extern "C" bool fn_029d8d78(void* p) { return true; }
