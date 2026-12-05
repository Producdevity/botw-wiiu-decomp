#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0211e05c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_0211e0b0(void* p) { return true; }

extern "C" bool fn_0212114c(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02121190(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_0212119c(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_021211a8(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_021211b4(void* p) { return false; }

extern "C" bool fn_021211bc(void* p) { return false; }

extern "C" bool fn_021211c4(void* p) { return true; }

extern "C" bool fn_021211cc(void* p) { return false; }

extern "C" bool fn_021211d4(void* p) { return false; }

extern "C" bool fn_021211dc(void* p) { return true; }

extern "C" void* fn_021211e8(void*, void*) { return 0; }

extern "C" int fn_021211f0(const void*) { return 0; }

extern "C" bool fn_021211f8(void* p) { return true; }

extern "C" void* fn_02121200(const void*) { return 0; }

extern "C" bool fn_02121208(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_0212121c(void*) {}

extern "C" void* fn_02121220(const void*, unsigned int) { return 0; }

extern "C" bool fn_021213b8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487a7c, data_10487a78, data_10026eec, Token,
                            data_10485ed4, data_10486d3c, data_10026edc, Token, data_10485ed0,
                            data_10486d38, data_10026ecc);

extern "C" bool fn_021213c0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
