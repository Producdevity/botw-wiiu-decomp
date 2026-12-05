#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_023e07e4(void* p) { return true; }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023e095c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_023e09d8(void* p) { return true; }

extern "C" bool fn_023e1f90(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_023e1fd4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_023e2018(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_023e205c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_023e2068(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_023e2074(void* p) { return false; }

extern "C" bool fn_023e207c(void* p) { return false; }

extern "C" bool fn_023e2084(void* p) { return true; }

extern "C" bool fn_023e208c(void* p) { return false; }

extern "C" bool fn_023e2094(void* p) { return false; }

extern "C" bool fn_023e209c(void* p) { return true; }

extern "C" void* fn_023e20a8(void*, void*) { return 0; }

extern "C" int fn_023e20b0(const void*) { return 0; }

extern "C" bool fn_023e20b8(void* p) { return true; }

extern "C" void* fn_023e20c0(const void*) { return 0; }

extern "C" bool fn_023e20c8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_023e20dc(void*) {}

extern "C" void* fn_023e20e0(const void*, unsigned int) { return 0; }

extern "C" bool fn_023e2598(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a7fc, data_1048a7f8, data_100a5864, Token,
                            data_10485ed4, data_10486d3c, data_100a5854, Token, data_10485ed0,
                            data_10486d38, data_100a5844);

extern "C" bool fn_023e25a0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
