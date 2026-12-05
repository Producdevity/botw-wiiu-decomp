#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029cd154(void* p) { return false; }

extern "C" bool fn_029cd15c(void* p) { return false; }

extern "C" bool fn_029cd168(void* p) { return true; }

extern "C" void fn_029cd2b0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029cd2c4(void* p) { return true; }

extern "C" unsigned char data_1017f0f8[];

extern "C" unsigned char data_1017f100[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ff7a8(void*, void*, void*);

extern "C" void fn_030ff740(void*, void*, const SafeString*);

extern "C" void fn_029cd640(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017f0f8;
        fn_030ff7a8(self, (char*)self + 20, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017f100;
    }
    fn_030ff740(self, (char*)self + 24, &key);
}
