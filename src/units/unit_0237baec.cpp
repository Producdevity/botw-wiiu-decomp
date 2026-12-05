#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0237aebc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0237af10(void* p) { return true; }

extern "C" bool fn_0237bd34(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_0237bd40(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_0237bd4c(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_0237bd58(void* p) { return false; }

extern "C" bool fn_0237bd60(void* p) { return false; }

extern "C" bool fn_0237bd68(void* p) { return true; }

extern "C" bool fn_0237bd70(void* p) { return false; }

extern "C" bool fn_0237bd78(void* p) { return false; }

extern "C" bool fn_0237bd80(void* p) { return true; }

extern "C" void* fn_0237bd8c(void*, void*) { return 0; }

extern "C" int fn_0237bd94(const void*) { return 0; }

extern "C" bool fn_0237bd9c(void* p) { return true; }

extern "C" void* fn_0237bda4(const void*) { return 0; }

extern "C" bool fn_0237bdac(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_0237bdc0(void*) {}

extern "C" void* fn_0237bdc4(const void*, unsigned int) { return 0; }

extern "C" bool fn_0237bdcc(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a274, data_1048a270, data_100936d8, Token,
                            data_10485ed4, data_10486d3c, data_100936c8, Token, data_10485ed0,
                            data_10486d38, data_100936b8);

extern "C" bool fn_0237bdd4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
