#include "botw/teardown.h"
#include "botw/safe_string.h"

extern "C" bool fn_029ae5e0(void* p) { return false; }

extern "C" bool fn_029ae5e8(void* p) { return false; }

extern "C" bool fn_029ae5f4(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_030ff6a0(void*, const void*);

extern "C" unsigned char data_10178b58[];

extern "C" void* fn_029ae600(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_030ff6a0(storage, a);
    *(const void**)((char*)storage + 16) = data_10178b58;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" void fn_029ae66c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_029ae680(void* p) { return true; }

extern "C" void fn_029ae688(unsigned char* obj) {
    unsigned char* target = *(unsigned char**)(obj + 20);
    if (target != 0) {
        target[0] = 1;
    }
}

extern "C" void fn_029ae6a4(unsigned char* obj) {
    unsigned char* target = *(unsigned char**)(obj + 20);
    if (target != 0) {
        target[0] = 0;
    }
}

extern "C" void fn_030ff8e4(void*, void*, void*);

extern "C" unsigned char data_10178b40[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_029ae6bc(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10178b40;
    }
    fn_030ff8e4(self, (char*)self + 20, &key);
}

extern "C" bool fn_029ae6fc(void* p) { return false; }

extern "C" bool fn_029ae704(void* p) { return false; }

extern "C" bool fn_029ae710(void* p) { return true; }

extern "C" void fn_0308e6d0(void*);

struct DualInterfaceObject;

extern "C" void fn_039883bc(DualInterfaceObject*, unsigned);

namespace {
struct DualInterfaceOwner {
    char unknown_0[0x24];
    char block_24[1];
};
} // namespace

extern "C" void fn_029ae7b4(void* object, int flags) {
    if (object != 0) {
        fn_039883bc(reinterpret_cast<DualInterfaceObject*>(
                        static_cast<DualInterfaceOwner*>(object)->block_24),
                    2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" bool fn_029ae808(void* p) { return true; }

extern "C" unsigned char data_10178cb8[];

extern "C" unsigned char data_10178cb0[];

extern "C" unsigned char data_10178cc8[];

extern "C" unsigned char data_10178cd8[];

extern "C" void fn_030ff7a8(void*, void*, void*);

extern "C" void fn_030ff810(void*, void*, const SafeString*);

struct Fn029af0bcSelf {
    unsigned char unknown_0[20];
    void* params[4];
};

extern "C" void fn_029af0bc(Fn029af0bcSelf* self) {
    SafeString key;
    key.vtable = &data_10263910;
    key.string = (const char*)data_10178cb8;
    if (true) {
        fn_030ff7a8(self, &self->params[0], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10178cb0;
    }
    if (true) {
        fn_030ff7a8(self, &self->params[1], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10178cc8;
    }
    if (true) {
        fn_030ff7a8(self, &self->params[2], &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10178cd8;
    }
    fn_030ff810(self, &self->params[3], &key);
}
