#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488614, data_10488618, data_10045ad0,
                            Token, data_10485ed4, data_10486d3c, data_10045ac0,
                            Token, data_10485ed0, data_10486d38, data_10045ab0);

extern "C" bool fn_021cec38(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
