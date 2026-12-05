#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048fd34, data_10493fe8, data_102d1250,
                            Token, data_10485ed4, data_10486d3c, data_102d1230,
                            Token, data_10485ed0, data_10486d38, data_102d1220);

extern "C" bool fn_034ff5d4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
