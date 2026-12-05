#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048ab2c, data_1048ab30, data_100aea68,
                            Token, data_10485ed4, data_10486d3c, data_100aea58,
                            Token, data_10485ed0, data_10486d38, data_100aea48);

extern "C" bool fn_02419488(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
