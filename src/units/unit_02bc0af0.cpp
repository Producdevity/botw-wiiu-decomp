#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_02c0378c(void* holder);

extern "C" void fn_02c0f270(void*, float);

namespace {
struct Owner {
    char padding_0[0x10];
    char holder[8];
    float* value;
};

struct Target {
    char padding_0[0x550];
    char state[1];
};
} // namespace

extern "C" void fn_02bc090c(void* owner, void* unused) {
    Owner* self = (Owner*)owner;
    Target* target = (Target*)fn_02c0378c(self->holder);

    if (target != 0) {
        fn_02c0f270(target->state, *self->value);
    }
}

extern "C" unsigned data_1050e740;

extern "C" float data_1050e744;

extern "C" float data_1050e748;

extern "C" unsigned data_1050e74c;

extern "C" const float data_101b7988;

extern "C" const float data_101b798c;

extern "C" void fn_02bc0af0() {
    data_1050e740 = 0;
    data_1050e744 = data_101b7988;
    data_1050e748 = data_101b798c;
    data_1050e74c = 0x8004efu;
}

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

extern "C" unsigned char data_101b7a90[];

extern "C" void fn_02bc0b30(void* self, int flags) {
    unsigned char* vtable = data_101b7a90;
    if (self != 0) {
        *(unsigned char**)((char*)self + 20) = vtable;
        fn_030eb73c((char*)self + 4, 2);
        if (flags & 1)
            fn_0308e6d0(self);
    }
}

extern "C" bool fn_02bc0b90(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_02bc0bd4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02bc0be0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02bc0bec(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02bc0bf8(void*) { return false; }

extern "C" bool fn_02bc0c00(void*) { return false; }

extern "C" bool fn_02bc0c08(void* p) { return true; }

extern "C" bool fn_02bc0c10(void*, void*) { return true; }

extern "C" bool fn_02bc0c18(void* p) { return false; }

extern "C" bool fn_02bc0c20(void* p) { return false; }

extern "C" bool fn_02bc0c28(void*) { return true; }

extern "C" void fn_02bc0c30(void*) {}

extern "C" void* fn_02bc0c34(void*, void*) { return 0; }

extern "C" int fn_02bc0c3c(const void*) { return 0; }

extern "C" bool fn_02bc0c44(void*, void*, void*) { return true; }

extern "C" void* fn_02bc0c4c(const void*) { return 0; }

extern "C" bool fn_02bc0c54(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02bc0c68(void*) {}

extern "C" void* fn_02bc0c6c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02bc0e08(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fc48, data_104905ac, data_101b7970, Token,
                            data_10485ed4, data_10486d3c, data_101b7960, Token, data_10485ed0,
                            data_10486d38, data_101b7950);

extern "C" bool fn_02bc0e10(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
