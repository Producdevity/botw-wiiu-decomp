#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02267420(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0226818c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_022681d0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022681dc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022681e8(void* p) { return false; }

extern "C" bool fn_022681f0(void* p) { return false; }

extern "C" bool fn_022681f8(void* p) { return true; }

extern "C" bool fn_02268200(void* p) { return true; }

extern "C" bool fn_02268208(void* p) { return false; }

extern "C" bool fn_02268210(void* p) { return false; }

extern "C" bool fn_02268218(void* p) { return true; }

extern "C" void* fn_02268224(void*, void*) { return 0; }

extern "C" int fn_0226822c(const void*) { return 0; }

extern "C" bool fn_02268234(void* p) { return true; }

extern "C" void* fn_0226823c(const void*) { return 0; }

extern "C" bool fn_02268244(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02268258(void*) {}

extern "C" void* fn_0226825c(const void*, unsigned int) { return 0; }

extern "C" bool fn_022683f4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104891f8, data_104891f4, data_10066708, Token,
                            data_10485ed4, data_10486d3c, data_100666f8, Token, data_10485ed0,
                            data_10486d38, data_100666e8);

extern "C" bool fn_022683fc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
