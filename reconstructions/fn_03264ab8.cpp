#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048fccc, data_10492914, data_1029a1c4,
                            Token, data_10485ed4, data_10486d3c, data_1029a1b4,
                            Token, data_10485ed0, data_10486d38, data_1029a1a4);

extern "C" bool fn_03264ab8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
