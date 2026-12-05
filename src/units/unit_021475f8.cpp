#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02147248(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0214729c(void* p) { return true; }

extern "C" bool fn_0214764c(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_02147658(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_02147664(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_02147670(void* p) { return false; }

extern "C" bool fn_02147678(void* p) { return false; }

extern "C" bool fn_02147680(void* p) { return true; }

extern "C" bool fn_02147688(void* p) { return false; }

extern "C" bool fn_02147690(void* p) { return false; }

extern "C" bool fn_02147698(void* p) { return true; }

extern "C" void* fn_021476a4(void*, void*) { return 0; }

extern "C" int fn_021476ac(const void*) { return 0; }

extern "C" bool fn_021476b4(void* p) { return true; }

extern "C" void* fn_021476bc(const void*) { return 0; }

extern "C" bool fn_021476c4(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_021476d8(void*) {}

extern "C" void* fn_021476dc(const void*, unsigned int) { return 0; }

extern "C" bool fn_021476e4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487ce8, data_10487cec, data_1002cde8, Token,
                            data_10485ed4, data_10486d3c, data_1002cdd8, Token, data_10485ed0,
                            data_10486d38, data_1002cdc8);

extern "C" bool fn_021476ec(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
