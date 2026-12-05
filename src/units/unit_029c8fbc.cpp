#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029c8cb0(void* p) { return false; }

extern "C" bool fn_029c8cb8(void* p) { return false; }

extern "C" bool fn_029c8cc4(void* p) { return true; }

extern "C" void fn_029c8d74(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029c8d88(void* p) { return true; }

extern "C" unsigned char data_1017e204[];

extern "C" unsigned char data_1017e214[];

extern "C" unsigned char data_1017e224[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_029c91a4(void*);

extern "C" void fn_030ff774(void*, void*, void*);

extern "C" void fn_030ff7a8(void*, void*, void*);

extern "C" void fn_029c8f20(void* self) {
    SafeString key;
    if (true) {
        if (true) {
            fn_029c91a4(self);
            key.vtable = &data_10263910;
            key.string = (const char*)data_1017e204;
            fn_030ff774(self, (char*)self + 32, &key);
            key.vtable = &data_10263910;
            key.string = (const char*)data_1017e214;
        }
        fn_030ff7a8(self, (char*)self + 36, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017e204;
        key.string = (const char*)data_1017e224;
    }
    fn_030ff7a8(self, (char*)self + 40, &key);
}

extern "C" unsigned data_104f85d4;

extern "C" float data_104f85d8;

extern "C" float data_104f85dc;

extern "C" unsigned data_104f85e0;

extern "C" const float data_1017e230;

extern "C" const float data_1017e234;

extern "C" void fn_029c8fbc() {
    data_104f85d4 = 0;
    data_104f85d8 = data_1017e230;
    data_104f85dc = data_1017e234;
    data_104f85e0 = 0x8004efu;
}
