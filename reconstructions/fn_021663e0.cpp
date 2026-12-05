#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10487f74, data_10487f78, data_10033608,
                            Token, data_10485ed4, data_10486d3c, data_100335f8,
                            Token, data_10485ed0, data_10486d38, data_100335e8);

extern "C" bool fn_021663e0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
