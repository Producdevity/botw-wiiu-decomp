#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02466430(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_02466484(void* p) { return true; }

extern "C" bool fn_024672bc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<3>(owner, output, key);
}

extern "C" bool fn_02467300(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_0246730c(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_02467318(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_02467324(void* p) { return false; }

extern "C" bool fn_0246732c(void* p) { return false; }

extern "C" bool fn_02467334(void* p) { return true; }

extern "C" bool fn_0246733c(void* p) { return false; }

extern "C" bool fn_02467344(void* p) { return false; }

extern "C" bool fn_0246734c(void* p) { return true; }

extern "C" void* fn_02467358(void*, void*) { return 0; }

extern "C" int fn_02467360(const void*) { return 0; }

extern "C" bool fn_02467368(void* p) { return true; }

extern "C" void* fn_02467370(const void*) { return 0; }

extern "C" bool fn_02467378(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_0246738c(void*) {}

extern "C" void* fn_02467390(const void*, unsigned int) { return 0; }

extern "C" bool fn_02467528(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048b000, data_1048b004, data_100bcea8, Token,
                            data_10485ed4, data_10486d3c, data_100bce98, Token, data_10485ed0,
                            data_10486d38, data_100bce88);

extern "C" bool fn_02467530(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
