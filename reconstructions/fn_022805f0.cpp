#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048942c, data_10489428, data_1006bce0,
                            Token, data_10485ed4, data_10486d3c, data_1006bcd0,
                            Token, data_10485ed0, data_10486d38, data_1006bcc0);

extern "C" bool fn_022805f0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
