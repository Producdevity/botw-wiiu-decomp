#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0220f3e0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0220f434(void* p) { return true; }

extern "C" bool fn_0220fd5c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_0220fda0(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_0220fdac(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_0220fdb8(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_0220fdc4(void* p) { return false; }

extern "C" bool fn_0220fdcc(void* p) { return false; }

extern "C" bool fn_0220fdd4(void* p) { return true; }

extern "C" bool fn_0220fddc(void* p) { return false; }

extern "C" bool fn_0220fde4(void* p) { return false; }

extern "C" bool fn_0220fdec(void* p) { return true; }

extern "C" void* fn_0220fdf8(void*, void*) { return 0; }

extern "C" int fn_0220fe00(const void*) { return 0; }

extern "C" bool fn_0220fe08(void* p) { return true; }

extern "C" void* fn_0220fe10(const void*) { return 0; }

extern "C" bool fn_0220fe18(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_0220fe2c(void*) {}

extern "C" void* fn_0220fe30(const void*, unsigned int) { return 0; }

extern "C" bool fn_0220ffc8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488bdc, data_10488bd8, data_10054f78, Token,
                            data_10485ed4, data_10486d3c, data_10054f68, Token, data_10485ed0,
                            data_10486d38, data_10054f58);

extern "C" bool fn_0220ffd0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
