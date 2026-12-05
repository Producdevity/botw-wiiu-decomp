#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020d2abc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_020d2b10(void* p) { return true; }

extern "C" bool fn_020d35bc(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_020d35c8(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_020d35d4(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_020d35e0(void* p) { return false; }

extern "C" bool fn_020d35e8(void* p) { return false; }

extern "C" bool fn_020d35f0(void* p) { return true; }

extern "C" bool fn_020d35f8(void* p) { return false; }

extern "C" bool fn_020d3600(void* p) { return false; }

extern "C" bool fn_020d3608(void* p) { return true; }

extern "C" void* fn_020d3614(void*, void*) { return 0; }

extern "C" int fn_020d361c(const void*) { return 0; }

extern "C" bool fn_020d3624(void* p) { return true; }

extern "C" void* fn_020d362c(const void*) { return 0; }

extern "C" bool fn_020d3634(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_020d3648(void*) {}

extern "C" void* fn_020d364c(const void*, unsigned int) { return 0; }

extern "C" bool fn_020d3654(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048759c, data_10487598, data_10019da8, Token,
                            data_10485ed4, data_10486d3c, data_10019d98, Token, data_10485ed0,
                            data_10486d38, data_10019d88);

extern "C" bool fn_020d365c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
