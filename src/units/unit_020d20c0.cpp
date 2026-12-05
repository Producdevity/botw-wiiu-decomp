#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020d1170(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_020d11c4(void* p) { return true; }

extern "C" bool fn_020d2134(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_020d2178(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_020d2184(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_020d2190(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_020d219c(void* p) { return false; }

extern "C" bool fn_020d21a4(void* p) { return false; }

extern "C" bool fn_020d21ac(void* p) { return true; }

extern "C" bool fn_020d21b4(void* p) { return false; }

extern "C" bool fn_020d21bc(void* p) { return false; }

extern "C" bool fn_020d21c4(void* p) { return true; }

extern "C" void* fn_020d21d0(void*, void*) { return 0; }

extern "C" int fn_020d21d8(const void*) { return 0; }

extern "C" bool fn_020d21e0(void* p) { return true; }

extern "C" void* fn_020d21e8(const void*) { return 0; }

extern "C" bool fn_020d21f0(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_020d2204(void*) {}

extern "C" void* fn_020d2208(const void*, unsigned int) { return 0; }

extern "C" bool fn_020d23a0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048756c, data_10487568, data_100199e0, Token,
                            data_10485ed4, data_10486d3c, data_100199d0, Token, data_10485ed0,
                            data_10486d38, data_100199c0);

extern "C" bool fn_020d23a8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
