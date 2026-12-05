#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488fac, data_10488fa8, data_1005ffb8,
                            Token, data_10485ed4, data_10486d3c, data_1005ffa8,
                            Token, data_10485ed0, data_10486d38, data_1005ff98);

extern "C" bool fn_02245eb4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
