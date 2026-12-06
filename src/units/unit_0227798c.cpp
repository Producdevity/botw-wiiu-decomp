#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

typedef int s32;

extern "C" void fn_0226c824(void*, void*);

extern "C" void fn_0308e6d0(void*);

extern "C" s32 data_10069d30;

namespace {
struct Layout {
    char unknown_0[0x10];
    s32* vtable;
};
} // namespace

extern "C" void fn_02277470(void* object, s32 flags) {
    if (object != 0) {
        ((Layout*)object)->vtable = &data_10069d30;
        fn_0226c824(object, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void fn_0226ca64(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_10069d20;

extern "C" void fn_02277938(void* object) {
    struct Pair {
        const void* data;
        const void* shared;
    } pair;

    fn_0226ca64(object);
    pair.shared = &data_10263910;
    pair.data = &data_10069d20;
    fn_030e9be0(object, (char*)object + 0x14, &pair.data);
}

extern "C" bool fn_02277bbc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02277bc8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02277bd4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02277be0(void* p) { return false; }

extern "C" bool fn_02277be8(void* p) { return false; }

extern "C" bool fn_02277bf0(void* p) { return true; }

extern "C" bool fn_02277bf8(void* p) { return false; }

extern "C" bool fn_02277c00(void* p) { return false; }

extern "C" bool fn_02277c08(void* p) { return true; }

extern "C" void* fn_02277c14(void*, void*) { return 0; }

extern "C" int fn_02277c1c(const void*) { return 0; }

extern "C" bool fn_02277c24(void* p) { return true; }

extern "C" void* fn_02277c2c(const void*) { return 0; }

extern "C" bool fn_02277c34(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02277c48(void*) {}

extern "C" void* fn_02277c4c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02277c54(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10489350, data_1048934c, data_10069cfc, Pointer,
                            data_1048926c, data_10489270, data_10069cec, Pointer, data_10485ed4,
                            data_10486d3c, data_10069cdc, Pointer, data_10485ed0, data_10486d38,
                            data_10069ccc);

extern "C" bool fn_02277c5c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
