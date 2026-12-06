#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023bf9ec(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_023bfa40(void* p) { return true; }

namespace {
struct OwnerFlagContext {
    void* owner;
    char unknown_4[0x2C];
    unsigned char flag;
};
} // namespace

extern "C" void fn_023bfae4(void*);

extern "C" void fn_023fec98(void*);

extern "C" void fn_02950904(void*);

extern "C" void fn_023bfcd8(void* object) {
    fn_023fec98(object);
    if (static_cast<OwnerFlagContext*>(object)->flag == 0) {
        fn_023bfae4(object);
    }
    fn_02950904(static_cast<OwnerFlagContext*>(object)->owner);
}

extern "C" bool fn_023c0004(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023c0010(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_023c001c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023c0028(void* p) { return false; }

extern "C" bool fn_023c0030(void* p) { return false; }

extern "C" bool fn_023c0038(void* p) { return true; }

extern "C" bool fn_023c0040(void* p) { return false; }

extern "C" bool fn_023c0048(void* p) { return false; }

extern "C" bool fn_023c0050(void* p) { return true; }

extern "C" void* fn_023c005c(void*, void*) { return 0; }

extern "C" int fn_023c0064(const void*) { return 0; }

extern "C" bool fn_023c006c(void* p) { return true; }

extern "C" void* fn_023c0074(const void*) { return 0; }

extern "C" bool fn_023c007c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023c0090(void*) {}

extern "C" void* fn_023c0094(const void*, unsigned int) { return 0; }

extern "C" bool fn_023c009c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048a6d4, data_1048a6d8, data_100a0a00, Pointer,
                            data_10487388, data_10487384, data_100a09f0, Pointer, data_10487130,
                            data_10487158, data_100a09e0, Token, data_10485ed4, data_10486d3c,
                            data_100a09d0, Token, data_10485ed0, data_10486d38, data_100a09c0);

extern "C" bool fn_023c00a4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
