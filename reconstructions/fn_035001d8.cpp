#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048fd38, data_10493fec, data_102d14bc,
                            Token, data_10485ed4, data_10486d3c, data_102d14ac,
                            Token, data_10485ed0, data_10486d38, data_102d149c);

extern "C" bool fn_035001d8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
