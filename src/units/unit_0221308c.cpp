#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0221d928(void*, const void*);

extern "C" unsigned char data_10055d5c[];

extern "C" void* fn_02212ddc(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(32);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0221d928(storage, a);
    *(const void**)((char*)storage + 12) = data_10055d5c;
    *(unsigned*)((char*)storage + 24) = 0;
    *(unsigned*)((char*)storage + 28) = 0;
    return storage;
}

extern "C" void fn_0221d998(void* object, unsigned flags);

extern "C" void fn_02212e4c(void* object, unsigned flags) {
    teardown::destroy<fn_0221d998, 0, 0>(object, flags);
}

typedef signed char s8;

typedef unsigned char u8;

extern "C" void fn_02212ea4(void*, void*);

extern "C" void fn_0221d9f4(char*);

namespace {
struct FlagPointerOwner {
    char unknown_0[0x1C];
    u8* flag;
};
} // namespace

extern "C" void fn_02212efc(s8* object) {
    fn_0221d9f4((char*)object);
    if (*reinterpret_cast<FlagPointerOwner*>(object)->flag == 0) {
        fn_02212ea4(object, 0);
    }
}

extern "C" unsigned char data_10055d3c[];

extern "C" unsigned char data_10055d48[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0221da1c(void*);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_02213010(void* self) {
    SafeString key;
    if (true) {
        fn_0221da1c(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10055d3c;
        fn_030e9d18(self, (char*)self + 24, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10055d48;
    }
    fn_030e9d18(self, (char*)self + 28, &key);
}

extern "C" bool fn_022130e0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022130ec(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022130f8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02213104(void*) { return false; }

extern "C" bool fn_0221310c(void*) { return false; }

extern "C" bool fn_02213114(void* p) { return true; }

extern "C" bool fn_0221311c(void* p) { return false; }

extern "C" bool fn_02213124(void* p) { return false; }

extern "C" bool fn_0221312c(void*) { return true; }

extern "C" void fn_02213134(void*) {}

extern "C" void* fn_02213138(void*, void*) { return 0; }

extern "C" int fn_02213140(const void*) { return 0; }

extern "C" bool fn_02213148(void*, void*, void*) { return true; }

extern "C" void* fn_02213150(const void*) { return 0; }

extern "C" bool fn_02213158(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0221316c(void*) {}

extern "C" void* fn_02213170(const void*, unsigned int) { return 0; }

extern "C" bool fn_02213178(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488c20, data_10488c24, data_10055d28, Pointer,
                            data_10487c80, data_10487c84, data_10055d18, Pointer, data_10485ed4,
                            data_10486d3c, data_10055d08, Pointer, data_10485ed0, data_10486d38,
                            data_10055cf8);

extern "C" bool fn_02213180(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
