#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488d28, data_10488d2c, data_10057fdc,
                            Token, data_10485ed4, data_10486d3c, data_10057fcc,
                            Token, data_10485ed0, data_10486d38, data_10057fbc);

extern "C" bool fn_0221a978(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
