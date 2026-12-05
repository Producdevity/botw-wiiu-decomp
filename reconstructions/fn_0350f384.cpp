#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10490198, data_104940e0, data_102d4050,
                            Token, data_10485ed8, data_10486e88, data_102d4040,
                            Token, data_10485ed0, data_10486d38, data_102d4030);

extern "C" bool fn_0350f384(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
