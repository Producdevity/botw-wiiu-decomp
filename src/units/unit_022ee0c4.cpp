#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02b3b9e0(void*, unsigned);

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_030eb73c(void*, unsigned);

namespace {
struct PairedSubobjectOwner {
    char unknown_0[0x4];
    char block_4[0x40];
    char block_44[1];
};
} // namespace

extern "C" void fn_022edd64(void* object, int flags) {
    if (object != 0) {
        fn_02b3b9e0(static_cast<PairedSubobjectOwner*>(object)->block_44, 2U);
        fn_030eb73c(static_cast<PairedSubobjectOwner*>(object)->block_4, 2U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void fn_02b3ba3c(void*, void*);

extern "C" void fn_032cbc00(void*);

extern "C" void fn_022edf10(char* self) {
    fn_02b3ba3c(self + 0x44, *(void**)self);
    fn_032cbc00(self);
}

extern "C" bool fn_022ee118(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_022ee15c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022ee168(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022ee174(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022ee180(void* p) { return false; }

extern "C" bool fn_022ee188(void* p) { return false; }

extern "C" bool fn_022ee190(void* p) { return true; }

extern "C" bool fn_022ee198(void* p) { return false; }

extern "C" bool fn_022ee1a0(void* p) { return false; }

extern "C" bool fn_022ee1a8(void* p) { return true; }

extern "C" void* fn_022ee1b4(void*, void*) { return 0; }

extern "C" int fn_022ee1bc(const void*) { return 0; }

extern "C" bool fn_022ee1c4(void* p) { return true; }

extern "C" void* fn_022ee1cc(const void*) { return 0; }

extern "C" bool fn_022ee1d4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022ee1e8(void*) {}

extern "C" void* fn_022ee1ec(const void*, unsigned int) { return 0; }

extern "C" bool fn_022ee384(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10489a0c, data_10489a08, data_1007b1d0, Pointer,
                            data_104874b0, data_104874bc, data_1007b1c0, Pointer, data_10485ed4,
                            data_10486d3c, data_1007b1b0, Pointer, data_10485ed0, data_10486d38,
                            data_1007b1a0);

extern "C" bool fn_022ee38c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
