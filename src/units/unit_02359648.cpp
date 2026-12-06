#include "botw/ghs_intrinsics.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02b61568(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        fn_02b61568((char*)object + 0x34, 2U);
        fn_030eb73c((char*)object + 4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_02357a28(void* object, unsigned flags) { destroy(object, flags); }

extern "C" bool fn_02357a88(void* p) { return true; }

extern "C" unsigned char fn_02357a90(void* p) { return *((unsigned char*)p + 60); }

typedef int s32;

extern "C" void fn_0370ea1c(void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_1008db20;

namespace {
struct Owner {
    char unknown_0[0x394];
    void* handle;
};
} // namespace

extern "C" void fn_02357d14(void** object) {
    struct {
        const void* first;
        const void* second;
    } args;
    void* handle;

    handle = ((Owner*)*object)->handle;
    if (handle != 0) {
        args.second = &data_10263910;
        args.first = &data_1008db20;
        fn_0370ea1c(handle, &args.first);
    }
}

namespace {
struct Actor {
    char unknown_0[0x364];
    s32 flags;
    char unknown_368[0x38];
    void* component;
};
} // namespace

extern "C" void fn_034c08f0(void*);

extern "C" void fn_037afa78(void*, int, int);

extern "C" void fn_02357d60(void** object) {
    Actor* actor = (Actor*)*object;
    if (actor->component != 0) {
        fn_034c08f0(actor->component);
    }
    fn_037afa78(actor, 2, 1);
    actor->flags |= 0x10;
}

extern "C" bool fn_023587a0(char* self) { return *(int*)(*(char**)(self + 20) + 0) == -1; }

extern "C" bool fn_0235969c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_023596e0(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_02359724(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_02359768(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02359774(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02359780(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0235978c(void* p) { return false; }

extern "C" bool fn_02359794(void* p) { return false; }

extern "C" bool fn_0235979c(void* p) { return true; }

extern "C" bool fn_023597a4(void* p) { return false; }

extern "C" bool fn_023597ac(void* p) { return false; }

extern "C" bool fn_023597b4(void* p) { return true; }

extern "C" void* fn_023597c0(void*, void*) { return 0; }

extern "C" int fn_023597c8(const void*) { return 0; }

extern "C" bool fn_023597d0(void* p) { return true; }

extern "C" void* fn_023597d8(const void*) { return 0; }

extern "C" bool fn_023597e0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023597f4(void*) {}

extern "C" void* fn_023597f8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02359e60(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487fcc, data_10487fd0, data_1008dae4, Token,
                            data_10485ed4, data_10486d3c, data_1008dad4, Token, data_10485ed0,
                            data_10486d38, data_1008dac4);

extern "C" bool fn_02359e68(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
