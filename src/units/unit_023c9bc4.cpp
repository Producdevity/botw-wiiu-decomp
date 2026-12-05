#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023c95a0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_023c95f4(void* p) { return true; }

extern "C" bool fn_023c9dec(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_023c9df8(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_023c9e04(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_023c9e10(void* p) { return false; }

extern "C" bool fn_023c9e18(void* p) { return false; }

extern "C" bool fn_023c9e20(void* p) { return true; }

extern "C" bool fn_023c9e28(void* p) { return false; }

extern "C" bool fn_023c9e30(void* p) { return false; }

extern "C" bool fn_023c9e38(void* p) { return true; }

extern "C" void* fn_023c9e44(void*, void*) { return 0; }

extern "C" int fn_023c9e4c(const void*) { return 0; }

extern "C" bool fn_023c9e54(void* p) { return true; }

extern "C" void* fn_023c9e5c(const void*) { return 0; }

extern "C" bool fn_023c9e64(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_023c9e78(void*) {}

extern "C" void* fn_023c9e7c(const void*, unsigned int) { return 0; }

extern "C" bool fn_023c9e84(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a71c, data_1048a720, data_100a1ffc, Token,
                            data_10485ed4, data_10486d3c, data_100a1fec, Token, data_10485ed0,
                            data_10486d38, data_100a1fdc);

extern "C" bool fn_023c9e8c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
