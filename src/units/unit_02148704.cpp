#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021478b0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02147904(void* p) { return true; }

extern "C" bool fn_02148758(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_02148764(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_02148770(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_0214877c(void* p) { return false; }

extern "C" bool fn_02148784(void* p) { return false; }

extern "C" bool fn_0214878c(void* p) { return true; }

extern "C" bool fn_02148794(void* p) { return false; }

extern "C" bool fn_0214879c(void* p) { return false; }

extern "C" bool fn_021487a4(void* p) { return true; }

extern "C" void* fn_021487b0(void*, void*) { return 0; }

extern "C" int fn_021487b8(const void*) { return 0; }

extern "C" bool fn_021487c0(void* p) { return true; }

extern "C" void* fn_021487c8(const void*) { return 0; }

extern "C" bool fn_021487d0(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_021487e4(void*) {}

extern "C" void* fn_021487e8(const void*, unsigned int) { return 0; }

extern "C" bool fn_021487f0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487cf4, data_10487cf0, data_1002cf54, Token,
                            data_10485ed4, data_10486d3c, data_1002cf44, Token, data_10485ed0,
                            data_10486d38, data_1002cf34);

extern "C" bool fn_021487f8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
