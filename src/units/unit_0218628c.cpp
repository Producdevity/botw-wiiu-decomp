#include "botw/ranged_handle.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02185be4(void* p) { return false; }

extern "C" bool fn_02185bec(void* p) { return false; }

struct Opaque_021866a8;

extern "C" void fn_021866a8(Opaque_021866a8* self, unsigned flags);

extern "C" void fn_0308e6d0(void*);

struct Opaque_02185ecc_b4 {
    RangedHandle handle_0;
    unsigned char unknown_1c[8];
    unsigned char handle_24[4];

    void release() {
        fn_0378da14(handle_24);
        handle_0.release();
    }
};

struct Opaque_02185ecc {
    unsigned char unknown_0[164];
    unsigned char handle_a4[4];
    unsigned char unknown_a8[12];
    Opaque_02185ecc_b4 member_b4;
    unsigned char unknown_dc[28];
    unsigned char handle_f8[4];
};

extern "C" void fn_02185ecc(Opaque_02185ecc* self, unsigned flags) {
    if (self) {
        fn_0378da14(self->handle_f8);
        if (&self->member_b4) {
            self->member_b4.release();
        }
        fn_0378da14(self->handle_a4);
        fn_021866a8((Opaque_021866a8*)self, 0);
        if (flags & 1) {
            fn_0308e6d0(self);
        }
    }
}

typedef unsigned* (*Getter)(void*);

extern "C" bool fn_02186244(void* self, void* object) {
    return *((Getter)(*(void* const* const*)object)[11])(object) == 134217886u;
}

extern "C" unsigned data_104a5f2c;

extern "C" float data_104a5f30;

extern "C" float data_104a5f34;

extern "C" unsigned data_104a5f38;

extern "C" const float data_10039194;

extern "C" const float data_10039198;

extern "C" void fn_0218628c() {
    data_104a5f2c = 0;
    data_104a5f30 = data_10039194;
    data_104a5f34 = data_10039198;
    data_104a5f38 = 0x8004efu;
}

extern "C" bool fn_021862cc(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021862d8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021862e4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021862f0(void* p) { return false; }

extern "C" bool fn_021862f8(void* p) { return false; }

extern "C" bool fn_02186300(void* p) { return true; }

extern "C" bool fn_02186308(void* p) { return true; }

extern "C" void* fn_02186314(void*, void*) { return 0; }

extern "C" int fn_0218631c(const void*) { return 0; }

extern "C" bool fn_02186324(void* p) { return true; }

extern "C" void* fn_0218632c(const void*) { return 0; }

extern "C" bool fn_02186334(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02186348(void*) {}

extern "C" void* fn_0218634c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02186354(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488188, data_1048818c, data_10039134, Pointer,
                            data_10488168, data_1048816c, data_10039124, Pointer, data_10485ed4,
                            data_10486d3c, data_100390dc, Pointer, data_10485ed0, data_10486d38,
                            data_100390cc);

extern "C" bool fn_02186360(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
