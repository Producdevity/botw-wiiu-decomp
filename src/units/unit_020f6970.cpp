#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020f51a0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_020f51f4(void* p) { return true; }

extern "C" bool fn_020f69c4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_020f6a08(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_020f6a14(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_020f6a20(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_020f6a2c(void* p) { return false; }

extern "C" bool fn_020f6a34(void* p) { return false; }

extern "C" bool fn_020f6a3c(void* p) { return true; }

extern "C" bool fn_020f6a44(void* p) { return false; }

extern "C" bool fn_020f6a4c(void* p) { return false; }

extern "C" bool fn_020f6a54(void* p) { return true; }

extern "C" void* fn_020f6a60(void*, void*) { return 0; }

extern "C" int fn_020f6a68(const void*) { return 0; }

extern "C" bool fn_020f6a70(void* p) { return true; }

extern "C" void* fn_020f6a78(const void*) { return 0; }

extern "C" bool fn_020f6a80(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_020f6a94(void*) {}

extern "C" void* fn_020f6a98(const void*, unsigned int) { return 0; }

extern "C" bool fn_020f6c30(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104877a0, data_1048779c, data_1001f3c0, Token,
                            data_10485ed4, data_10486d3c, data_1001f3b0, Token, data_10485ed0,
                            data_10486d38, data_1001f3a0);

extern "C" bool fn_020f6c38(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
