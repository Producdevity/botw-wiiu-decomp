#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048a788, data_1048a78c, data_100a3690,
                            Token, data_10485ed4, data_10486d3c, data_100a3618,
                            Token, data_10485ed0, data_10486d38, data_100a3608);

extern "C" bool fn_023d4410(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
