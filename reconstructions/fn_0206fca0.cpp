#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10486e0c, data_10486e10, data_1000b9b0,
                            Token, data_10485ed4, data_10486d3c, data_1000b9a0,
                            Token, data_10485ed0, data_10486d38, data_1000b990);

extern "C" bool fn_0206fca0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
