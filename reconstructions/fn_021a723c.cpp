#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_104883a4, data_104883a8, data_1003e6d0,
                            Token, data_10485ed4, data_10486d3c, data_1003e6c0,
                            Token, data_10485ed0, data_10486d38, data_1003e6b0);

extern "C" bool fn_021a723c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
