#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10487ad8, data_10487ad4, data_10027f24,
                            Token, data_10485ed4, data_10486d3c, data_10027f14,
                            Token, data_10485ed0, data_10486d38, data_10027f04);

extern "C" bool fn_0212ba08(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
