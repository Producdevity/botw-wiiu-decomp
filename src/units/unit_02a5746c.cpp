#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_02a56dd4(void* p) { return false; }

extern "C" bool fn_02a56ddc(void* p) { return false; }

extern "C" bool fn_02a56de4(void* p) { return true; }

extern "C" bool fn_02a56dec(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_02a56df8(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02a56ef4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char data_1018dff4[];

extern "C" unsigned char data_1018e00c[];

extern "C" unsigned char data_1018e018[];

extern "C" unsigned char data_1018e000[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0314b334(void*, void*, void*);

extern "C" void fn_0314b1c8(void*, void*, void*);

struct Fn02a573b8Self {
    unsigned char unknown_0[16];
    void* params[4];
};

extern "C" void fn_02a573b8(Fn02a573b8Self* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_1018dff4;
    if (true) {
        fn_0314b334(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1018e00c;
    }
    if (true) {
        fn_0314b334(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1018e018;
    }
    if (true) {
        fn_0314b334(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1018e000;
    }
    fn_0314b1c8(self, &self->params[3], &key);
}
