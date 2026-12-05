#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029da454(void* p) { return false; }

extern "C" bool fn_029da45c(void* p) { return false; }

extern "C" bool fn_029da468(void* p) { return true; }

extern "C" void fn_029da500(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029da514(void* p) { return true; }

extern "C" unsigned char data_10182404[];

extern "C" unsigned char data_101823fc[];

extern "C" unsigned char data_10182414[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ff774(void*, void*, void*);

extern "C" void fn_030ff7a8(void*, void*, void*);

extern "C" void fn_029da590(void* self) {
    SafeString* key_ref;
    const char* name;
    SafeString key;
    const char* next_name;
    SafeString* last_ref;
    if (true) {
        if (true) {
            key.vtable = &data_10263910;
            next_name = (const char*)data_101823fc;
            key.string = (const char*)data_10182404;
            key_ref = &key;
            fn_030ff774(self, (char*)self + 20, key_ref);
            key.vtable = &data_10263910;
            name = next_name;
            key_ref->string = name;
        }
        fn_030ff7a8(self, (char*)self + 24, key_ref);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10182414;
    }
    last_ref = key_ref;
    fn_030ff7a8(self, (char*)self + 28, last_ref);
}

extern "C" unsigned data_104fa498;

extern "C" float data_104fa49c;

extern "C" float data_104fa4a0;

extern "C" unsigned data_104fa4a4;

extern "C" const float data_10182420;

extern "C" const float data_10182424;

extern "C" void fn_029da624() {
    data_104fa498 = 0;
    data_104fa49c = data_10182420;
    data_104fa4a0 = data_10182424;
    data_104fa4a4 = 0x8004efu;
}
