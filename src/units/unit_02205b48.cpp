#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02205294(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_022052e8(void* p) { return true; }

extern "C" bool fn_02205b9c(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_02205ba8(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_02205bb4(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_02205bc0(void* p) { return false; }

extern "C" bool fn_02205bc8(void* p) { return false; }

extern "C" bool fn_02205bd0(void* p) { return true; }

extern "C" bool fn_02205bd8(void* p) { return false; }

extern "C" bool fn_02205be0(void* p) { return false; }

extern "C" bool fn_02205be8(void* p) { return true; }

extern "C" void* fn_02205bf4(void*, void*) { return 0; }

extern "C" int fn_02205bfc(const void*) { return 0; }

extern "C" bool fn_02205c04(void* p) { return true; }

extern "C" void* fn_02205c0c(const void*) { return 0; }

extern "C" bool fn_02205c14(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_02205c28(void*) {}

extern "C" void* fn_02205c2c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02205c34(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488ac0, data_10488abc, data_10052798, Token,
                            data_10485ed4, data_10486d3c, data_10052788, Token, data_10485ed0,
                            data_10486d38, data_10052778);

extern "C" bool fn_02205c3c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
