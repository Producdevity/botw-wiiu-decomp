#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048a998, data_1048a99c, data_100aa210,
                            Token, data_10485ed4, data_10486d3c, data_100aa200,
                            Token, data_10485ed0, data_10486d38, data_100aa1f0);

extern "C" bool fn_023fff6c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
