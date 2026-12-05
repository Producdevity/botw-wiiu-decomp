#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048a9bc, data_1048a9b8, data_100aa6a4,
                            Token, data_10485ed4, data_10486d3c, data_100aa694,
                            Token, data_10485ed0, data_10486d38, data_100aa684);

extern "C" bool fn_02401f6c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
