#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048ad2c, data_1048ad30, data_100b3a1c,
                            Token, data_10485ed4, data_10486d3c, data_100b3a0c,
                            Token, data_10485ed0, data_10486d38, data_100b39fc);

extern "C" bool fn_0242fc64(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
