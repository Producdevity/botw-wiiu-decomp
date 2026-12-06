#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029c5f5c(void* p) { return false; }

extern "C" bool fn_029c5f64(void* p) { return false; }

extern "C" bool fn_029c5f70(void* p) { return true; }

extern "C" void fn_029c6038(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029c604c(void* p) { return true; }

namespace {
struct Vtable {
    char unknown_0[0x74];
    void (*method_74)(void*);
};

struct VtableFlagOwner {
    char unknown_0[0x10];
    Vtable* vtable;
    unsigned char* flag_14;
};
} // namespace

extern "C" void fn_029c6054(void* object);

extern "C" void fn_029c612c(void* object) {
    VtableFlagOwner* view = static_cast<VtableFlagOwner*>(object);
    if (*view->flag_14 != 0) {
        static_cast<VtableFlagOwner*>(object)->vtable->method_74(object);
        fn_029c6054(object);
    }
}

extern "C" unsigned char data_1017da8c[];

extern "C" unsigned char data_1017da94[];

extern "C" unsigned char data_1017da9c[];

extern "C" unsigned char data_1017daac[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ff810(void*, void*, const SafeString*);

extern "C" void fn_030ff740(void*, void*, const SafeString*);

struct Fn029c61d8Self {
    unsigned char unknown_0[20];
    void* params[4];
};

extern "C" void fn_029c61d8(Fn029c61d8Self* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_1017da8c;
    if (true) {
        fn_030ff810(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017da94;
    }
    if (true) {
        fn_030ff810(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017da9c;
    }
    if (true) {
        fn_030ff810(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1017daac;
    }
    fn_030ff740(self, &self->params[3], &key);
}
