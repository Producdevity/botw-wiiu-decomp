#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048b000, data_1048b004, data_100bcea8,
                            Token, data_10485ed4, data_10486d3c, data_100bce98,
                            Token, data_10485ed0, data_10486d38, data_100bce88);

extern "C" bool fn_02467530(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
