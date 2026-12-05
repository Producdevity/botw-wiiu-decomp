#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048a1d0, data_1048a1d4, data_100918b0,
                            Token, data_10485ed4, data_10486d3c, data_100918a0,
                            Token, data_10485ed0, data_10486d38, data_10091890);

extern "C" bool fn_0236f4d8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
