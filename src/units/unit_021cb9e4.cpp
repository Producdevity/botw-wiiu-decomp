#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021caf00(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_021caf54(void* p) { return true; }

extern "C" bool fn_021cba38(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_021cba44(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_021cba50(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_021cba5c(void* p) { return false; }

extern "C" bool fn_021cba64(void* p) { return false; }

extern "C" bool fn_021cba6c(void* p) { return true; }

extern "C" bool fn_021cba74(void* p) { return false; }

extern "C" bool fn_021cba7c(void* p) { return false; }

extern "C" bool fn_021cba84(void* p) { return true; }

extern "C" void* fn_021cba90(void*, void*) { return 0; }

extern "C" int fn_021cba98(const void*) { return 0; }

extern "C" bool fn_021cbaa0(void* p) { return true; }

extern "C" void* fn_021cbaa8(const void*) { return 0; }

extern "C" bool fn_021cbab0(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_021cbac4(void*) {}

extern "C" void* fn_021cbac8(const void*, unsigned int) { return 0; }

extern "C" bool fn_021cbad0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104885e8, data_104885ec, data_10045070, Token,
                            data_10485ed4, data_10486d3c, data_10045030, Token, data_10485ed0,
                            data_10486d38, data_10045020);

extern "C" bool fn_021cbad8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
