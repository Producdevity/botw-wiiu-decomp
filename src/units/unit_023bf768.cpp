#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_023bf094(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_023bf0e8(void* p) { return true; }

extern "C" bool fn_023bf7bc(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_023bf7c8(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_023bf7d4(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_023bf7e0(void* p) { return false; }

extern "C" bool fn_023bf7e8(void* p) { return false; }

extern "C" bool fn_023bf7f0(void* p) { return true; }

extern "C" bool fn_023bf7f8(void* p) { return false; }

extern "C" bool fn_023bf800(void* p) { return false; }

extern "C" bool fn_023bf808(void* p) { return true; }

extern "C" void* fn_023bf814(void*, void*) { return 0; }

extern "C" int fn_023bf81c(const void*) { return 0; }

extern "C" bool fn_023bf824(void* p) { return true; }

extern "C" void* fn_023bf82c(const void*) { return 0; }

extern "C" bool fn_023bf834(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_023bf848(void*) {}

extern "C" void* fn_023bf84c(const void*, unsigned int) { return 0; }

extern "C" bool fn_023bf854(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048a6d0, data_1048a6cc, data_100a0828, Token,
                            data_10485ed4, data_10486d3c, data_100a0818, Token, data_10485ed0,
                            data_10486d38, data_100a0808);

extern "C" bool fn_023bf85c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
