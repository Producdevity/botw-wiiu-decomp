#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020832d4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02083328(void* p) { return true; }

extern "C" bool fn_02083878(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_02083884(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_02083890(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_0208389c(void* p) { return false; }

extern "C" bool fn_020838a4(void* p) { return false; }

extern "C" bool fn_020838ac(void* p) { return true; }

extern "C" bool fn_020838b4(void* p) { return false; }

extern "C" bool fn_020838bc(void* p) { return false; }

extern "C" bool fn_020838c4(void* p) { return true; }

extern "C" void* fn_020838d0(void*, void*) { return 0; }

extern "C" int fn_020838d8(const void*) { return 0; }

extern "C" bool fn_020838e0(void* p) { return true; }

extern "C" void* fn_020838e8(const void*) { return 0; }

extern "C" bool fn_020838f0(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_02083904(void*) {}

extern "C" void* fn_02083908(const void*, unsigned int) { return 0; }

extern "C" bool fn_02083ac0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487064, data_10487068, data_1000f744, Token,
                            data_10485ed4, data_10486d3c, data_1000f734, Token, data_10485ed0,
                            data_10486d38, data_1000f724);

extern "C" bool fn_02083ac8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
