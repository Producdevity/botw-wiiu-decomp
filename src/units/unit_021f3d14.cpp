#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021f3310(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_021f3364(void* p) { return true; }

extern "C" bool fn_021f3d68(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_021f3dac(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_021f3db8(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_021f3dc4(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_021f3dd0(void* p) { return false; }

extern "C" bool fn_021f3dd8(void* p) { return false; }

extern "C" bool fn_021f3de0(void* p) { return true; }

extern "C" bool fn_021f3de8(void* p) { return false; }

extern "C" bool fn_021f3df0(void* p) { return false; }

extern "C" bool fn_021f3df8(void* p) { return true; }

extern "C" void* fn_021f3e04(void*, void*) { return 0; }

extern "C" int fn_021f3e0c(const void*) { return 0; }

extern "C" bool fn_021f3e14(void* p) { return true; }

extern "C" void* fn_021f3e1c(const void*) { return 0; }

extern "C" bool fn_021f3e24(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_021f3e38(void*) {}

extern "C" void* fn_021f3e3c(const void*, unsigned int) { return 0; }

extern "C" bool fn_021f3fd4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488964, data_10488960, data_1004e9dc, Token,
                            data_10485ed4, data_10486d3c, data_1004e9cc, Token, data_10485ed0,
                            data_10486d38, data_1004e9bc);

extern "C" bool fn_021f3fdc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
