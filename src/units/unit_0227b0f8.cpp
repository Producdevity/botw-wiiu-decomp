#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0227add0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0227ae24(void* p) { return true; }

extern "C" bool fn_0227b14c(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_0227b158(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_0227b164(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_0227b170(void* p) { return false; }

extern "C" bool fn_0227b178(void* p) { return false; }

extern "C" bool fn_0227b180(void* p) { return true; }

extern "C" bool fn_0227b188(void* p) { return false; }

extern "C" bool fn_0227b190(void* p) { return false; }

extern "C" bool fn_0227b198(void* p) { return true; }

extern "C" void* fn_0227b1a4(void*, void*) { return 0; }

extern "C" int fn_0227b1ac(const void*) { return 0; }

extern "C" bool fn_0227b1b4(void* p) { return true; }

extern "C" void* fn_0227b1bc(const void*) { return 0; }

extern "C" bool fn_0227b1c4(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_0227b1d8(void*) {}

extern "C" void* fn_0227b1dc(const void*, unsigned int) { return 0; }

extern "C" bool fn_0227b1e4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104893c8, data_104893cc, data_1006ac70, Token,
                            data_10485ed4, data_10486d3c, data_1006ac60, Token, data_10485ed0,
                            data_10486d38, data_1006ac50);

extern "C" bool fn_0227b1ec(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
