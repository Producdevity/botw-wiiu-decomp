#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021f9f34(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_021f9f88(void* p) { return true; }

extern "C" bool fn_021fa3f4(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_021fa400(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_021fa40c(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_021fa418(void* p) { return false; }

extern "C" bool fn_021fa420(void* p) { return false; }

extern "C" bool fn_021fa428(void* p) { return true; }

extern "C" bool fn_021fa430(void* p) { return false; }

extern "C" bool fn_021fa438(void* p) { return false; }

extern "C" bool fn_021fa440(void* p) { return true; }

extern "C" void* fn_021fa44c(void*, void*) { return 0; }

extern "C" int fn_021fa454(const void*) { return 0; }

extern "C" bool fn_021fa45c(void* p) { return true; }

extern "C" void* fn_021fa464(const void*) { return 0; }

extern "C" bool fn_021fa46c(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_021fa480(void*) {}

extern "C" void* fn_021fa484(const void*, unsigned int) { return 0; }

extern "C" bool fn_021fa48c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104889e0, data_104889e4, data_1004fe28, Token,
                            data_10485ed4, data_10486d3c, data_1004fe18, Token, data_10485ed0,
                            data_10486d38, data_1004fe08);

extern "C" bool fn_021fa494(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
