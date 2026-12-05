#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048fd0c, data_104925dc, data_102818e0,
                            Token, data_10485ed4, data_10486d3c, data_102818d0,
                            Token, data_10485ed0, data_10486d38, data_102818c0);

extern "C" bool fn_03114394(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
