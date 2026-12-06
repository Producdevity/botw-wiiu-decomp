#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029afd78(void* p) { return false; }

extern "C" bool fn_029afd80(void* p) { return false; }

extern "C" bool fn_029afd8c(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_10179140[];

extern "C" void* fn_029afd98(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(36);
        if (!storage)
            return storage;
    }
    fn_030ff6a0(storage, arg);
    *(const void**)((char*)storage + 16) = data_10179140;
    return storage;
}

extern "C" void fn_029afdfc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029afe10(void* p) { return true; }

extern "C" unsigned char data_10179120[];

extern "C" unsigned char data_10179118[];

extern "C" unsigned char data_10179130[];

extern "C" unsigned char data_10179128[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_030ff7a8(void*, void*, void*);

struct Fn029affc0Self {
    unsigned char unknown_0[20];
    void* params[4];
};

extern "C" void fn_029affc0(Fn029affc0Self* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_10179120;
    if (true) {
        fn_030ff7a8(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10179118;
    }
    if (true) {
        fn_030ff7a8(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10179130;
    }
    if (true) {
        fn_030ff7a8(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10179128;
    }
    fn_030ff7a8(self, &self->params[3], &key);
}

extern "C" unsigned data_104f64a4;

extern "C" float data_104f64a8;

extern "C" float data_104f64ac;

extern "C" unsigned data_104f64b0;

extern "C" const float data_10179138;

extern "C" const float data_1017913c;

extern "C" void fn_029b0074() {
    data_104f64a4 = 0;
    data_104f64a8 = data_10179138;
    data_104f64ac = data_1017913c;
    data_104f64b0 = 0x8004efu;
}
