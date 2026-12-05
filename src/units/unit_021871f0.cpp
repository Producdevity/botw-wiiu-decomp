#include "botw/ranged_handle.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0218645c(void* p) { return (char*)p + 16; }

extern "C" void* fn_02186468(void* p) { return (char*)p + 16; }

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void* object, unsigned flags);

struct Opaque_021866a8_54 {
    RangedHandle handle_0;
    unsigned char unknown_1c[8];
    unsigned char handle_24[4];

    void release() {
        fn_0378da14(handle_24);
        handle_0.release();
    }
};

struct Opaque_021866a8_20 {
    RangedHandle handle_0;
    unsigned char unknown_1c[8];
    unsigned char handle_24[4];

    void release() {
        fn_0378da14(handle_24);
        handle_0.release();
    }
};

struct Opaque_021866a8 {
    unsigned char unknown_0[4];
    unsigned char base_4[4];
    unsigned char unknown_8[24];
    Opaque_021866a8_20 member_20;
    unsigned char unknown_48[12];
    Opaque_021866a8_54 member_54;
};

extern "C" void fn_021866a8(Opaque_021866a8* self, unsigned flags) {
    if (self) {
        if (&self->member_54) {
            self->member_54.release();
        }
        if (&self->member_20) {
            self->member_20.release();
        }
        fn_030eb73c(self->base_4, 2);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

extern "C" int fn_02186780() { return 1; }

extern "C" bool fn_02187418(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<8>(owner, output, key);
}

extern "C" bool fn_0218745c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02187468(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02187474(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02187480(void* p) { return false; }

extern "C" bool fn_02187488(void* p) { return false; }

extern "C" bool fn_02187490(void* p) { return true; }

extern "C" bool fn_02187498(void* p) { return true; }

extern "C" void* fn_021874a4(void*, void*) { return 0; }

extern "C" int fn_021874ac(const void*) { return 0; }

extern "C" bool fn_021874b4(void* p) { return true; }

extern "C" void* fn_021874bc(const void*) { return 0; }

extern "C" bool fn_021874c4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021874d8(void*) {}

extern "C" void* fn_021874dc(const void*, unsigned int) { return 0; }

extern "C" bool fn_02187674(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488168, data_1048816c, data_10039300, Token,
                            data_10485ed4, data_10486d3c, data_100392c0, Token, data_10485ed0,
                            data_10486d38, data_100392b0);

extern "C" bool fn_02187680(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
