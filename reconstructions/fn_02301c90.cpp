#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10489b68, data_10489b6c, data_1007e708,
                            Token, data_10485ed4, data_10486d3c, data_1007e6f8,
                            Token, data_10485ed0, data_10486d38, data_1007e6e8);

extern "C" bool fn_02301c90(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
