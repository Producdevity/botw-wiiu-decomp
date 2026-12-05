#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0221599c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_022159f0(void* p) { return true; }

extern "C" bool fn_0221601c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02216060(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_0221606c(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_02216078(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_02216084(void* p) { return false; }

extern "C" bool fn_0221608c(void* p) { return false; }

extern "C" bool fn_02216094(void* p) { return true; }

extern "C" bool fn_0221609c(void* p) { return false; }

extern "C" bool fn_022160a4(void* p) { return false; }

extern "C" bool fn_022160ac(void* p) { return true; }

extern "C" void* fn_022160b8(void*, void*) { return 0; }

extern "C" int fn_022160c0(const void*) { return 0; }

extern "C" bool fn_022160c8(void* p) { return true; }

extern "C" void* fn_022160d0(const void*) { return 0; }

extern "C" bool fn_022160d8(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_022160ec(void*) {}

extern "C" void* fn_022160f0(const void*, unsigned int) { return 0; }

extern "C" bool fn_02216288(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488c84, data_10488c80, data_10056930, Token,
                            data_10485ed4, data_10486d3c, data_10056920, Token, data_10485ed0,
                            data_10486d38, data_10056910);

extern "C" bool fn_02216290(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
