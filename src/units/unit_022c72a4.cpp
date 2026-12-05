#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022c5eb8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_022c5f0c(void* p) { return true; }

extern "C" bool fn_022c72f8(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_022c733c(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_022c7348(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_022c7354(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_022c7360(void* p) { return false; }

extern "C" bool fn_022c7368(void* p) { return false; }

extern "C" bool fn_022c7370(void* p) { return true; }

extern "C" bool fn_022c7378(void* p) { return false; }

extern "C" bool fn_022c7380(void* p) { return false; }

extern "C" bool fn_022c7388(void* p) { return true; }

extern "C" void* fn_022c7394(void*, void*) { return 0; }

extern "C" int fn_022c739c(const void*) { return 0; }

extern "C" bool fn_022c73a4(void* p) { return true; }

extern "C" void* fn_022c73ac(const void*) { return 0; }

extern "C" bool fn_022c73b4(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_022c73c8(void*) {}

extern "C" void* fn_022c73cc(const void*, unsigned int) { return 0; }

extern "C" bool fn_022c7564(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10489844, data_10489840, data_100758e4, Token,
                            data_10485ed4, data_10486d3c, data_100758d4, Token, data_10485ed0,
                            data_10486d38, data_100758c4);

extern "C" bool fn_022c756c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
