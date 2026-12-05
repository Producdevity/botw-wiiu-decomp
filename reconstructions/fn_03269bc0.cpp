#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048fd44, data_10492920, data_1029ad10,
                            Token, data_10485ed4, data_10486d3c, data_1029ad00,
                            Token, data_10485ed0, data_10486d38, data_1029acf0);

extern "C" bool fn_03269bc0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
