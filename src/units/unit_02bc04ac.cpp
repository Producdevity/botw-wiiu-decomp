#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

namespace {
struct Source {
    unsigned char padding_0[0x10];
    unsigned char holder[8];
    const float* amount;
};

struct Target {
    unsigned char padding_0[0x550];
    unsigned char gauge[1];
};
} // namespace

extern "C" void* fn_02c0378c(void* holder);

extern "C" void fn_02c0f3e0(void*, float);

extern "C" void fn_02bc02c8(void* object, void* unused) {
    Source* source = (Source*)object;
    Target* target = (Target*)fn_02c0378c(source->holder);
    if (target != 0) {
        fn_02c0f3e0(target->gauge, *source->amount);
    }
}

extern "C" unsigned data_1050e730;

extern "C" float data_1050e734;

extern "C" float data_1050e738;

extern "C" unsigned data_1050e73c;

extern "C" const float data_101b7838;

extern "C" const float data_101b783c;

extern "C" void fn_02bc04ac() {
    data_1050e730 = 0;
    data_1050e734 = data_101b7838;
    data_1050e738 = data_101b783c;
    data_1050e73c = 0x8004efu;
}

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

extern "C" unsigned char data_101b7940[];

extern "C" void fn_02bc04ec(void* self, int flags) {
    unsigned char* vtable = data_101b7940;
    if (self != 0) {
        *(unsigned char**)((char*)self + 20) = vtable;
        fn_030eb73c((char*)self + 4, 2);
        if (flags & 1)
            fn_0308e6d0(self);
    }
}

extern "C" bool fn_02bc054c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_02bc0590(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02bc059c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02bc05a8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02bc05b4(void*) { return false; }

extern "C" bool fn_02bc05bc(void*) { return false; }

extern "C" bool fn_02bc05c4(void* p) { return true; }

extern "C" bool fn_02bc05cc(void*, void*) { return true; }

extern "C" bool fn_02bc05d4(void* p) { return false; }

extern "C" bool fn_02bc05dc(void* p) { return false; }

extern "C" bool fn_02bc05e4(void*) { return true; }

extern "C" void fn_02bc05ec(void*) {}

extern "C" void* fn_02bc05f0(void*, void*) { return 0; }

extern "C" int fn_02bc05f8(const void*) { return 0; }

extern "C" bool fn_02bc0600(void*, void*, void*) { return true; }

extern "C" void* fn_02bc0608(const void*) { return 0; }

extern "C" bool fn_02bc0610(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02bc0624(void*) {}

extern "C" void* fn_02bc0628(const void*, unsigned int) { return 0; }

extern "C" bool fn_02bc07c4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fc44, data_104905a8, data_101b7824, Token,
                            data_10485ed4, data_10486d3c, data_101b7814, Token, data_10485ed0,
                            data_10486d38, data_101b7804);

extern "C" bool fn_02bc07cc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
