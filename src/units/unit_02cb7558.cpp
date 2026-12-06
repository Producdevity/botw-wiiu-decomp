#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02cb6ba4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02cb6bf8(const unsigned char*) { return false; }

extern "C" void fn_02cb6c00(void*) {}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02cb79ec(void*, const void*);

extern "C" unsigned char data_101d4eec[];

extern "C" void* fn_02cb6c04(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(96);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02cb79ec(storage, a);
    *(const void**)((char*)storage + 12) = data_101d4eec;
    *(unsigned*)((char*)storage + 76) = 0;
    *(unsigned*)((char*)storage + 80) = 0;
    *(unsigned*)((char*)storage + 84) = 0;
    *(unsigned*)((char*)storage + 88) = 0;
    *(unsigned char*)((char*)storage + 92) = 0;
    return storage;
}

struct InferredObject;

extern "C" unsigned int fn_02d82148(const void*);

namespace {
struct TargetFlagGate {
    InferredObject* target;
    char unknown_4[0x58];
    unsigned char flag;
};
} // namespace

extern "C" unsigned char fn_02cb6c80(void* object) {
    TargetFlagGate* self = static_cast<TargetFlagGate*>(object);
    int result = 1;

    if (fn_02d82148(self->target) == 0 && self->flag == 0) {
        result = 0;
    }
    return result;
}

extern "C" unsigned char data_101d4ec0[];

extern "C" unsigned char data_101d4ecc[];

extern "C" const unsigned char data_10263910;

struct PlayerParashawlGlideBase;

extern "C" void fn_02cb8a48(PlayerParashawlGlideBase*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_02cb74dc(void* self) {
    SafeString key;
    if (true) {
        fn_02cb8a48((PlayerParashawlGlideBase*)self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d4ec0;
        fn_030e9be0(self, (char*)self + 76, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101d4ecc;
    }
    fn_030e9be0(self, (char*)self + 80, &key);
}

extern "C" bool fn_02cb7780(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02cb778c(void*) { return false; }

extern "C" bool fn_02cb7794(void*) { return false; }

extern "C" bool fn_02cb779c(void* p) { return true; }

extern "C" bool fn_02cb77a4(void*, void*) { return true; }

extern "C" bool fn_02cb77ac(void* p) { return false; }

extern "C" bool fn_02cb77b4(void* p) { return false; }

extern "C" bool fn_02cb77bc(void*) { return true; }

extern "C" void fn_02cb77c4(void*) {}

extern "C" void* fn_02cb77c8(void*, void*) { return 0; }

extern "C" int fn_02cb77d0(const void*) { return 0; }

extern "C" bool fn_02cb77d8(void*, void*, void*) { return true; }

extern "C" void* fn_02cb77e0(const void*) { return 0; }

extern "C" bool fn_02cb77e8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02cb77fc(void*) {}

extern "C" void* fn_02cb7800(const void*, unsigned int) { return 0; }

extern "C" bool fn_02cb7808(void*, const void*) { return true; }
