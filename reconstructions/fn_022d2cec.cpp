#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104898e4, data_104898e8, data_1007795c,
                            Token, data_10485ed4, data_10486d3c, data_1007794c,
                            Token, data_10485ed0, data_10486d38, data_1007793c);

extern "C" bool fn_022d2cec(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
