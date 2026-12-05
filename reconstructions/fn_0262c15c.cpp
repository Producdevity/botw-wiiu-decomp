#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048c09c, data_1048c0a0, data_100fb328,
                            Token, data_10485ed8, data_10486e88, data_100fb318,
                            Token, data_10485ed0, data_10486d38, data_100fb308);

extern "C" bool fn_0262c15c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
