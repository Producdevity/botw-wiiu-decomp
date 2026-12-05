#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048fe24, data_10492e38, data_102b0eb8,
                            Token, data_10485ed4, data_10486d3c, data_102b0ea8,
                            Token, data_10485ed0, data_10486d38, data_102b0e98);

extern "C" bool fn_03327660(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
