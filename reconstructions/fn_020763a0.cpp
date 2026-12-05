#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10486eac, data_10486eb0, data_1000cc3c,
                            Token, data_10485ed4, data_10486d3c, data_1000cc2c,
                            Token, data_10485ed0, data_10486d38, data_1000cc1c);

extern "C" bool fn_020763a0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
