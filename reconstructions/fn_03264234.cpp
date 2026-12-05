#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048fcc4, data_1049290c, data_10299f24,
                            Token, data_10485ed4, data_10486d3c, data_10299f14,
                            Token, data_10485ed0, data_10486d38, data_10299f04);

extern "C" bool fn_03264234(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
