#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022df2f0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_022df344(void* p) { return true; }

extern "C" bool fn_022dfde4(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_022dfe28(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_022dfe34(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_022dfe40(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_022dfe4c(void* p) { return false; }

extern "C" bool fn_022dfe54(void* p) { return false; }

extern "C" bool fn_022dfe5c(void* p) { return true; }

extern "C" bool fn_022dfe64(void* p) { return false; }

extern "C" bool fn_022dfe6c(void* p) { return false; }

extern "C" bool fn_022dfe74(void* p) { return true; }

extern "C" void* fn_022dfe80(void*, void*) { return 0; }

extern "C" int fn_022dfe88(const void*) { return 0; }

extern "C" bool fn_022dfe90(void* p) { return true; }

extern "C" void* fn_022dfe98(const void*) { return 0; }

extern "C" bool fn_022dfea0(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_022dfeb4(void*) {}

extern "C" void* fn_022dfeb8(const void*, unsigned int) { return 0; }

extern "C" bool fn_022e0050(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489938, data_10489934, data_100789ac, Token,
                            data_10485ed4, data_10486d3c, data_1007899c, Token, data_10485ed0,
                            data_10486d38, data_1007898c);

extern "C" bool fn_022e0058(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
