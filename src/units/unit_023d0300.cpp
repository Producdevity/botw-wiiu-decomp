#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023cf2a4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_023cf2f8(void* p) { return true; }

extern "C" bool fn_023d0548(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_023d058c(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_023d0598(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_023d05a4(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_023d05b0(void* p) { return false; }

extern "C" bool fn_023d05b8(void* p) { return false; }

extern "C" bool fn_023d05c0(void* p) { return true; }

extern "C" bool fn_023d05c8(void* p) { return false; }

extern "C" bool fn_023d05d0(void* p) { return false; }

extern "C" bool fn_023d05d8(void* p) { return true; }

extern "C" void* fn_023d05e4(void*, void*) { return 0; }

extern "C" int fn_023d05ec(const void*) { return 0; }

extern "C" bool fn_023d05f4(void* p) { return true; }

extern "C" void* fn_023d05fc(const void*) { return 0; }

extern "C" bool fn_023d0604(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_023d0618(void*) {}

extern "C" void* fn_023d061c(const void*, unsigned int) { return 0; }

extern "C" bool fn_023d07b4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a758, data_1048a754, data_100a2dc0, Token,
                            data_10485ed4, data_10486d3c, data_100a2db0, Token, data_10485ed0,
                            data_10486d38, data_100a2da0);

extern "C" bool fn_023d07bc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
