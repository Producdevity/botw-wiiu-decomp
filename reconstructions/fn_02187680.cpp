#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488168, data_1048816c, data_10039300,
                            Token, data_10485ed4, data_10486d3c, data_100392c0,
                            Token, data_10485ed0, data_10486d38, data_100392b0);

extern "C" bool fn_02187680(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
