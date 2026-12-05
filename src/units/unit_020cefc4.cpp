#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020ce8e4(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_020ce938(void* p) { return true; }

extern "C" bool fn_020cf018(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_020cf024(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_020cf030(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_020cf03c(void* p) { return false; }

extern "C" bool fn_020cf044(void* p) { return false; }

extern "C" bool fn_020cf04c(void* p) { return true; }

extern "C" bool fn_020cf054(void* p) { return false; }

extern "C" bool fn_020cf05c(void* p) { return false; }

extern "C" bool fn_020cf064(void* p) { return true; }

extern "C" void* fn_020cf070(void*, void*) { return 0; }

extern "C" int fn_020cf078(const void*) { return 0; }

extern "C" bool fn_020cf080(void* p) { return true; }

extern "C" void* fn_020cf088(const void*) { return 0; }

extern "C" bool fn_020cf090(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_020cf0a4(void*) {}

extern "C" void* fn_020cf0a8(const void*, unsigned int) { return 0; }

extern "C" bool fn_020cf0b0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048753c, data_10487538, data_10019240, Token,
                            data_10485ed4, data_10486d3c, data_10019230, Token, data_10485ed0,
                            data_10486d38, data_10019220);

extern "C" bool fn_020cf0b8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
