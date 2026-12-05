#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02210130(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02210184(void* p) { return true; }

extern "C" bool fn_022107c8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0221080c(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_02210818(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_02210824(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_02210830(void* p) { return false; }

extern "C" bool fn_02210838(void* p) { return false; }

extern "C" bool fn_02210840(void* p) { return true; }

extern "C" bool fn_02210848(void* p) { return false; }

extern "C" bool fn_02210850(void* p) { return false; }

extern "C" bool fn_02210858(void* p) { return true; }

extern "C" void* fn_02210864(void*, void*) { return 0; }

extern "C" int fn_0221086c(const void*) { return 0; }

extern "C" bool fn_02210874(void* p) { return true; }

extern "C" void* fn_0221087c(const void*) { return 0; }

extern "C" bool fn_02210884(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_02210898(void*) {}

extern "C" void* fn_0221089c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02210a34(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488b98, data_10488b9c, data_10055148, Token,
                            data_10485ed4, data_10486d3c, data_10055138, Token, data_10485ed0,
                            data_10486d38, data_10055128);

extern "C" bool fn_02210a3c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
