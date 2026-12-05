#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10487f8c, data_10487f90, data_10088b3c,
                            Token, data_10485ed4, data_10486d3c, data_10088b2c,
                            Token, data_10485ed0, data_10486d38, data_10088b1c);

extern "C" bool fn_0233ca58(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
