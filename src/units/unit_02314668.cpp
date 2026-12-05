#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02313fd4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02314028(void* p) { return true; }

extern "C" bool fn_02314d94(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_02314da0(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_02314dac(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_02314db8(void* p) { return false; }

extern "C" bool fn_02314dc0(void* p) { return false; }

extern "C" bool fn_02314dc8(void* p) { return true; }

extern "C" bool fn_02314dd0(void* p) { return false; }

extern "C" bool fn_02314dd8(void* p) { return false; }

extern "C" bool fn_02314de0(void* p) { return true; }

extern "C" void* fn_02314dec(void*, void*) { return 0; }

extern "C" int fn_02314df4(const void*) { return 0; }

extern "C" bool fn_02314dfc(void* p) { return true; }

extern "C" void* fn_02314e04(const void*) { return 0; }

extern "C" bool fn_02314e0c(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_02314e20(void*) {}

extern "C" void* fn_02314e24(const void*, unsigned int) { return 0; }

extern "C" bool fn_02314e2c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489cf8, data_10489cfc, data_10083040, Token,
                            data_10485ed4, data_10486d3c, data_10083030, Token, data_10485ed0,
                            data_10486d38, data_10083020);

extern "C" bool fn_02314e34(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
