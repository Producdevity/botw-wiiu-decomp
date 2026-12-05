#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104873e8, data_10495dc8, data_103282e0,
                            Token, data_104873e4, data_10495dc4, data_103282d0,
                            Token, data_10486300, data_10495dac, data_103282c0);

extern "C" bool fn_038627ac(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
