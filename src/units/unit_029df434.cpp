#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029df110(void* p) { return false; }

extern "C" bool fn_029df118(void* p) { return false; }

extern "C" bool fn_029df124(void* p) { return true; }

extern "C" void fn_029df1c0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029df1d4(void* p) { return true; }

extern "C" void fn_029df2b0() {}

extern "C" void fn_029df2b4(int value, void* object) {
    *(int*)((char*)object + 3980) = 0;
    *(int*)((char*)object + 3984) = 0;
}

extern "C" unsigned char data_101835b8[];

extern "C" unsigned char data_101835c0[];

extern "C" unsigned char data_101835cc[];

extern "C" unsigned char data_101835d8[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ff7a8(void*, void*, void*);

extern "C" void fn_030ff810(void*, void*, const SafeString*);

struct Fn029df368Self {
    unsigned char unknown_0[20];
    void* params[4];
};

extern "C" void fn_029df368(void* object) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_101835b8;
    if (true) {
        fn_030ff7a8(object, &static_cast<Fn029df368Self*>(object)->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101835c0;
    }
    if (true) {
        fn_030ff7a8(object, &static_cast<Fn029df368Self*>(object)->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101835cc;
    }
    if (true) {
        fn_030ff7a8(object, &static_cast<Fn029df368Self*>(object)->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101835d8;
    }
    fn_030ff810(object, &static_cast<Fn029df368Self*>(object)->params[3], &key);
}
