#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10493fc0, data_10493fc4, data_102d0a5c,
                            Token, data_10486280, data_10492664, data_102d0a0c,
                            Token, data_1048627c, data_10492660, data_102d09fc);

extern "C" bool fn_034fc77c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
