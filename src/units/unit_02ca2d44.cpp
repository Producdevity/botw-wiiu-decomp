#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02ca2998(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02ca29ec(void* p) { return true; }

struct InferredObject;

extern "C" unsigned int fn_02d82148(const void*);

namespace {
struct TargetFlagGate {
    InferredObject* target;
    char unknown_4[0x50];
    unsigned char flag;
};
} // namespace

extern "C" unsigned char fn_02ca2a68(void* object) {
    TargetFlagGate* self = static_cast<TargetFlagGate*>(object);
    int result = 1;

    if (fn_02d82148(self->target) == 0 && self->flag == 0) {
        result = 0;
    }
    return result;
}

typedef int s32;

typedef float f32;

typedef s32 (*VirtualFn)(void*);

namespace {
struct VTable {
    VirtualFn slots[528];
};

struct DispatchObject {
    unsigned char unknown_0[0xE8];
    VTable* vtable;
};
} // namespace

extern "C" void fn_02cb89ec(void*);

extern "C" void fn_02d4b63c(void*, float);

extern "C" void fn_0335d74c(void);

extern "C" f32 data_101d2048;

extern "C" void fn_02ca2c74(void** owner) {
    fn_02cb89ec(owner);
    fn_02d4b63c(*owner, data_101d2048);
    DispatchObject* object = (DispatchObject*)*owner;
    object->vtable->slots[527](object);
    fn_0335d74c();
}

extern "C" unsigned char data_101d2060[];

extern "C" unsigned char data_101d206c[];

extern "C" const unsigned char data_10263910;

struct PlayerParashawlGlideBase;

extern "C" void fn_02cb8a48(PlayerParashawlGlideBase*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_02ca2cc8(void* self) {
    SafeString key;
    if (true) {
        fn_02cb8a48((PlayerParashawlGlideBase*)self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d2060;
        fn_030e9be0(self, (char*)self + 76, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d206c;
    }
    fn_030e9be0(self, (char*)self + 80, &key);
}

extern "C" bool fn_02ca2f6c(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02ca2f78(void*) { return false; }

extern "C" bool fn_02ca2f80(void*) { return false; }

extern "C" bool fn_02ca2f88(void* p) { return true; }

extern "C" bool fn_02ca2f90(void*, void*) { return true; }

extern "C" bool fn_02ca2f98(void* p) { return false; }

extern "C" bool fn_02ca2fa0(void* p) { return false; }

extern "C" bool fn_02ca2fa8(void*) { return true; }

extern "C" void fn_02ca2fb0(void*) {}

extern "C" void* fn_02ca2fb4(void*, void*) { return 0; }

extern "C" int fn_02ca2fbc(const void*) { return 0; }

extern "C" bool fn_02ca2fc4(void*, void*, void*) { return true; }

extern "C" void* fn_02ca2fcc(const void*) { return 0; }

extern "C" bool fn_02ca2fd4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02ca2fe8(void*) {}

extern "C" void* fn_02ca2fec(const void*, unsigned int) { return 0; }

extern "C" bool fn_02ca2ff4(void*, const void*) { return true; }
