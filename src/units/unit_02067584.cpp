#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0206671c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02066770(void*) { return true; }

extern "C" void fn_037924b4(void*, float);

extern "C" int fn_0379253c(void*, float);

extern "C" float data_1000a720;

namespace {
struct FlaggedBlockOwner {
    char unknown_0[0xB];
    unsigned char flags;
    char unknown_c[0x30];
    char block_3c[1];
};
} // namespace

extern "C" void fn_02067530(void* object, float value) {
    fn_037924b4(static_cast<FlaggedBlockOwner*>(object)->block_3c, value);
    if (fn_0379253c(static_cast<FlaggedBlockOwner*>(object)->block_3c, data_1000a720) != 0) {
        static_cast<FlaggedBlockOwner*>(object)->flags |= 4;
    }
}

extern "C" unsigned data_1049ab58;

extern "C" float data_1049ab5c;

extern "C" float data_1049ab60;

extern "C" unsigned data_1049ab64;

extern "C" const float data_1000a7e0;

extern "C" const float data_1000a7e4;

extern "C" void fn_02067584() {
    data_1049ab58 = 0;
    data_1049ab5c = data_1000a7e0;
    data_1049ab60 = data_1000a7e4;
    data_1049ab64 = 0x8004efu;
}

extern "C" bool fn_020675c4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02067608(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02067614(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02067620(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0206762c(void*) { return false; }

extern "C" bool fn_02067634(void*) { return false; }

extern "C" bool fn_0206763c(void*) { return true; }

extern "C" bool fn_02067644(void*) { return false; }

extern "C" bool fn_0206764c(void*) { return false; }

extern "C" bool fn_02067654(void*) { return true; }

extern "C" void* fn_02067660(void*, void*) { return 0; }

extern "C" int fn_02067668(const void*) { return 0; }

extern "C" bool fn_02067670(void*) { return true; }

extern "C" void* fn_02067678(const void*) { return 0; }

extern "C" bool fn_02067680(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02067694(void*) {}

extern "C" void* fn_02067698(const void*, unsigned int) { return 0; }

extern "C" bool fn_02067830(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10486d50, data_10486d4c, data_1000a710, Token,
                            data_10485ed4, data_10486d3c, data_1000a700, Token, data_10485ed0,
                            data_10486d38, data_1000a6f0);

extern "C" bool fn_02067838(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
