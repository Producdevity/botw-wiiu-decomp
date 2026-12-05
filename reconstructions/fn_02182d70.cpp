#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488148, data_1048814c, data_100386a0,
                            Token, data_10485ed4, data_10486d3c, data_10038680,
                            Token, data_10485ed0, data_10486d38, data_10038670);

extern "C" bool fn_02182d70(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
