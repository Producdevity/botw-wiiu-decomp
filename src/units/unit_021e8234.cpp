#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021e7c20(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_021e7c74(void* p) { return true; }

extern "C" void fn_021e8108(int a0) {}

extern "C" void fn_037924b4(void*, float);

extern "C" int fn_0379253c(void*, float);

extern "C" float data_1004c328;

namespace {
struct FlaggedBlockOwner {
    char unknown_0[0xB];
    unsigned char flags;
    char unknown_c[0x1C];
    char block_28[1];
};
} // namespace

extern "C" void fn_021e81e0(void* object, float value) {
    fn_037924b4(static_cast<FlaggedBlockOwner*>(object)->block_28, value);
    if (fn_0379253c(static_cast<FlaggedBlockOwner*>(object)->block_28, data_1004c328) != 0) {
        static_cast<FlaggedBlockOwner*>(object)->flags |= 4;
    }
}

extern "C" unsigned data_104aac24;

extern "C" float data_104aac28;

extern "C" float data_104aac2c;

extern "C" unsigned data_104aac30;

extern "C" const float data_1004c39c;

extern "C" const float data_1004c3a0;

extern "C" void fn_021e8234() {
    data_104aac24 = 0;
    data_104aac28 = data_1004c39c;
    data_104aac2c = data_1004c3a0;
    data_104aac30 = 0x8004efu;
}

extern "C" bool fn_021e8274(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021e8280(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021e828c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021e8298(void* p) { return false; }

extern "C" bool fn_021e82a0(void* p) { return false; }

extern "C" bool fn_021e82a8(void* p) { return true; }

extern "C" bool fn_021e82b0(void* p) { return false; }

extern "C" bool fn_021e82b8(void* p) { return false; }

extern "C" bool fn_021e82c0(void* p) { return true; }

extern "C" void* fn_021e82cc(void*, void*) { return 0; }

extern "C" int fn_021e82d4(const void*) { return 0; }

extern "C" bool fn_021e82dc(void* p) { return true; }

extern "C" void* fn_021e82e4(const void*) { return 0; }

extern "C" bool fn_021e82ec(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021e8300(void*) {}

extern "C" void* fn_021e8304(const void*, unsigned int) { return 0; }

extern "C" bool fn_021e830c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048735c, data_10487360, data_1004c318, Token,
                            data_10485ed4, data_10486d3c, data_1004c308, Token, data_10485ed0,
                            data_10486d38, data_1004c2f8);

extern "C" bool fn_021e8314(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
