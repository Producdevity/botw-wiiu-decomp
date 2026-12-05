#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020810a8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_020810fc(void* p) { return true; }

extern "C" bool fn_02081e20(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_02081e2c(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_02081e38(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_02081e44(void* p) { return false; }

extern "C" bool fn_02081e4c(void* p) { return false; }

extern "C" bool fn_02081e54(void* p) { return true; }

extern "C" bool fn_02081e5c(void* p) { return false; }

extern "C" bool fn_02081e64(void* p) { return false; }

extern "C" bool fn_02081e6c(void* p) { return true; }

extern "C" void* fn_02081e78(void*, void*) { return 0; }

extern "C" int fn_02081e80(const void*) { return 0; }

extern "C" bool fn_02081e88(void* p) { return true; }

extern "C" void* fn_02081e90(const void*) { return 0; }

extern "C" bool fn_02081e98(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_02081eac(void*) {}

extern "C" void* fn_02081eb0(const void*, unsigned int) { return 0; }

extern "C" bool fn_02082068(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048702c, data_10487030, data_1000eff4, Token,
                            data_10485ed4, data_10486d3c, data_1000efe4, Token, data_10485ed0,
                            data_10486d38, data_1000efd4);

extern "C" bool fn_02082070(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
