#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0235afbc(void* object, unsigned flags);

extern "C" void fn_0235c6c8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_0235afbc, 0, 0>(object, release_flags);
}

struct Prefix_0235c71c {
    unsigned char unknown_00[24];
    const void* vtable;
    unsigned char unknown_1c[32];
};
struct Tail_0235c71c {
    unsigned char unknown_00[24];
    unsigned char handle[12];
};
struct Opaque_0235c71c : Prefix_0235c71c, Tail_0235c71c {};
extern "C" const unsigned char data_1008e724[];

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_020de238(void* object, unsigned flags);

extern "C" void fn_0235c71c(Opaque_0235c71c* object, unsigned flags) {
    if (object) {
        object->vtable = data_1008e724;
        Tail_0235c71c& tail = *object;
        if (&tail)
            fn_0378da14(object->handle);
        fn_020de238(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

typedef int s32;

extern "C" void fn_020deda0(void*);

extern "C" bool fn_030e9b44(const void*, void*, const void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1008e5e0;

namespace {
struct SubobjectOwner {
    unsigned char unknown_0[0x38];
    unsigned char member_38[1];
};

struct TypeRecord {
    const void* type;
    const void* base;
};
} // namespace

extern "C" void fn_0235ca04(void* object) {
    TypeRecord record;

    fn_020deda0(object);
    record.base = &data_10263910;
    record.type = &data_1008e5e0;
    fn_030e9b44(object, static_cast<SubobjectOwner*>(object)->member_38, &record.type);
}

extern "C" bool fn_0235cc20(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0235cc2c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0235cc38(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0235cc44(void* p) { return false; }

extern "C" bool fn_0235cc4c(void* p) { return false; }

extern "C" bool fn_0235cc54(void* p) { return true; }

extern "C" bool fn_0235cc5c(void* p) { return false; }

extern "C" bool fn_0235cc64(void* p) { return true; }

extern "C" void* fn_0235cc70(void*, void*) { return 0; }

extern "C" int fn_0235cc78(const void*) { return 0; }

extern "C" bool fn_0235cc80(void* p) { return true; }

extern "C" void* fn_0235cc88(const void*) { return 0; }

extern "C" bool fn_0235cc90(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0235cca4(void*) {}

extern "C" void* fn_0235cca8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0235ccb0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048a0a4, data_1048a0a8, data_1008e5c8, Pointer,
                            data_10487654, data_10487658, data_1008e588, Pointer, data_10486d78,
                            data_10486e2c, data_1008e578, Token, data_10485ed4, data_10486d3c,
                            data_1008e568, Token, data_10485ed0, data_10486d38, data_1008e558);

extern "C" bool fn_0235ccc0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
