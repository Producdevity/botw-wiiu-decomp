#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10487eac, data_10487ea8, data_100314ac,
                            Token, data_10485ed4, data_10486d3c, data_1003149c,
                            Token, data_10485ed0, data_10486d38, data_1003148c);

extern "C" bool fn_0215efa8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
